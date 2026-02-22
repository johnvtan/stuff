use rand::random;
use std::net::{Ipv4Addr, UdpSocket};
use structopt::StructOpt;

#[derive(Debug, Default)]
#[repr(C)]
struct DNSHeader {
    txn_id: u16,
    flags: u16,
    num_questions: u16,
    num_answers: u16,
    num_authorities: u16,
    num_additionals: u16,
}

const HEADER_SIZE: usize = std::mem::size_of::<DNSHeader>();

impl DNSHeader {
    fn encode(&self) -> Vec<u8> {
        let mut bytes = Vec::with_capacity(HEADER_SIZE);
        bytes.extend_from_slice(&self.txn_id.to_be_bytes());
        bytes.extend_from_slice(&self.flags.to_be_bytes());
        bytes.extend_from_slice(&self.num_questions.to_be_bytes());
        bytes.extend_from_slice(&self.num_answers.to_be_bytes());
        bytes.extend_from_slice(&self.num_authorities.to_be_bytes());
        bytes.extend_from_slice(&self.num_additionals.to_be_bytes());
        assert!(bytes.len() == 12);
        bytes
    }

    fn decode(buffer: &mut SimpleBuffer) -> Self {
        assert!(buffer.remaining() >= HEADER_SIZE);
        Self {
            txn_id: u16::from_be_bytes(buffer.read_slice(2).try_into().unwrap()),
            flags: u16::from_be_bytes(buffer.read_slice(2).try_into().unwrap()),
            num_questions: u16::from_be_bytes(buffer.read_slice(2).try_into().unwrap()),
            num_answers: u16::from_be_bytes(buffer.read_slice(2).try_into().unwrap()),
            num_authorities: u16::from_be_bytes(buffer.read_slice(2).try_into().unwrap()),
            num_additionals: u16::from_be_bytes(buffer.read_slice(2).try_into().unwrap()),
        }
    }
}

fn encode_name(name: &str) -> Vec<u8> {
    let mut bytes = vec![];
    for part in name.as_bytes().split(|b| *b == b'.') {
        assert!(part.len() <= u8::max_value() as usize);
        bytes.push(part.len() as u8);
        bytes.extend_from_slice(part);
    }

    bytes.push(0);
    bytes
}

const COMPRESSED_NAME: u8 = 0b11 << 6;
const POINTER_MASK: u8 = !COMPRESSED_NAME;
fn decode_name(buf: &mut SimpleBuffer) -> String {
    let mut name = String::new();
    // println!("{:?}", &buf.data[buf.pos..buf.data.len()]);
    loop {
        let len = buf.read_one();
        if len == 0 {
            // pop last '.'
            name.pop();
            break;
        }

        if len & COMPRESSED_NAME == COMPRESSED_NAME {
            let pointer =
                u16::from_be_bytes([len & POINTER_MASK, buf.read_one()].try_into().unwrap());
            // println!("len {:b} pointer {}", len, pointer);

            // seek to pointer
            let current = buf.pos;
            buf.pos = pointer as usize;

            // println!("curr {} new_pos {}", current, buf.pos);
            name.push_str(&decode_name(buf));
            // println!("after pointer{}", name);

            // restore original position (after the pointer)
            buf.pos = current;
            // println!("back to {}", buf.pos);
            return name;
        }

        for _ in 0..len {
            name.push(buf.read_one() as char);
        }
        name.push('.');
    }
    name
}

#[derive(Debug, Default)]
struct DNSQuestion {
    name: String,
    type_: u16,
    class: u16,
}

impl DNSQuestion {
    fn encode(&self) -> Vec<u8> {
        let mut bytes = encode_name(&self.name);
        bytes.extend_from_slice(&self.type_.to_be_bytes());
        bytes.extend_from_slice(&self.class.to_be_bytes());
        bytes
    }

    fn decode(buffer: &mut SimpleBuffer) -> Self {
        let name = decode_name(buffer);
        let ret = Self {
            name,
            type_: u16::from_be_bytes(buffer.read_slice(2).try_into().unwrap()),
            class: u16::from_be_bytes(buffer.read_slice(2).try_into().unwrap()),
        };
        ret
    }
}

#[derive(Debug)]
struct DNSRecord {
    name: String,
    class: u16,
    ttl: u32,
    data: DNSRecordData,
}

#[derive(Debug)]
enum DNSRecordData {
    Ipv4(Ipv4Addr),
    Nameserver(String),
}

const IPV4_RECORD_TYPE: u16 = 1;
const NS_RECORD_TYPE: u16 = 2;
const IPV6_RECORD_TYPE: u16 = 28;
impl DNSRecord {
    fn decode(buffer: &mut SimpleBuffer) -> Option<Self> {
        let name = decode_name(buffer);
        let type_ = buffer.read_u16_be();
        let class = buffer.read_u16_be();
        let ttl = buffer.read_u32_be();
        let data_len = buffer.read_u16_be() as usize;

        // todo this is kind of mess, we need to remember to read data_len always but it's
        // convenient in the nameserver scenario to not do that.
        let data = match type_ {
            IPV4_RECORD_TYPE => {
                let data_bytes = buffer.read_slice(data_len);
                assert!(data_bytes.len() == 4);
                DNSRecordData::Ipv4(Ipv4Addr::new(
                    data_bytes[0],
                    data_bytes[1],
                    data_bytes[2],
                    data_bytes[3],
                ))
            }
            NS_RECORD_TYPE => DNSRecordData::Nameserver(decode_name(buffer)),
            IPV6_RECORD_TYPE => {
                // println!("unhandled ipv6 address, skipping");
                let _ = buffer.read_slice(data_len);
                return None;
            }
            ty => {
                // println!("unhandled type {}", ty);
                let _ = buffer.read_slice(data_len);
                return None;
            }
        };

        Some(Self {
            name,
            class,
            ttl,
            data,
        })
    }

    fn is_ipv4(&self) -> bool {
        match self.data {
            DNSRecordData::Ipv4(_) => true,
            _ => false,
        }
    }

    fn get_ipv4(&self) -> Ipv4Addr {
        match self.data {
            DNSRecordData::Ipv4(addr) => addr,
            _ => panic!("huh"),
        }
    }

    fn is_nameserver(&self) -> bool {
        match self.data {
            DNSRecordData::Nameserver(_) => true,
            _ => false,
        }
    }

    fn get_nameserver(&self) -> String {
        match &self.data {
            DNSRecordData::Nameserver(s) => s.clone(),
            _ => panic!("no"),
        }
    }
}

#[derive(Default, Debug)]
struct DNSPacket {
    txn_id: u16,
    flags: u16,
    questions: Vec<DNSQuestion>,
    answers: Vec<DNSRecord>,
    authorities: Vec<DNSRecord>,
    additionals: Vec<DNSRecord>,
}

impl DNSPacket {
    fn decode(buffer: &mut SimpleBuffer) -> Self {
        let header = DNSHeader::decode(buffer);
        let mut packet = Self {
            txn_id: header.txn_id,
            flags: header.flags,
            questions: Vec::with_capacity(header.num_questions as usize),
            answers: Vec::with_capacity(header.num_answers as usize),
            authorities: Vec::with_capacity(header.num_authorities as usize),
            additionals: Vec::with_capacity(header.num_additionals as usize),
        };

        for _ in 0..header.num_questions {
            packet.questions.push(DNSQuestion::decode(buffer));
        }

        for _ in 0..header.num_answers {
            if let Some(r) = DNSRecord::decode(buffer) {
                packet.answers.push(r);
            }
        }

        for _ in 0..header.num_authorities {
            if let Some(r) = DNSRecord::decode(buffer) {
                packet.authorities.push(r);
            }
        }

        for _ in 0..header.num_additionals {
            if let Some(r) = DNSRecord::decode(buffer) {
                packet.additionals.push(r);
            }
        }

        packet
    }
}

struct SimpleBuffer {
    data: Vec<u8>,
    pos: usize,
}

impl SimpleBuffer {
    fn new(data: Vec<u8>) -> Self {
        Self { data, pos: 0 }
    }

    fn read_one(&mut self) -> u8 {
        let byte = self.data[self.pos];
        self.pos += 1;
        byte
    }

    fn read_u16_be(&mut self) -> u16 {
        u16::from_be_bytes(self.read_slice(2).try_into().unwrap())
    }

    fn read_u32_be(&mut self) -> u32 {
        u32::from_be_bytes(self.read_slice(4).try_into().unwrap())
    }

    fn read_slice(&mut self, n: usize) -> &[u8] {
        let slice = &self.data[self.pos..self.pos + n];
        self.pos += n;
        slice
    }

    fn remaining(&self) -> usize {
        self.data.len() - self.pos
    }
}

const CLASS_IN: u16 = 1;
const RECURSION_DESIRED: u16 = 1 << 8;
fn build_dns_query(domain_name: &str, record_type: u16) -> Vec<u8> {
    let question = DNSQuestion {
        name: domain_name.to_owned(),
        type_: record_type,
        class: CLASS_IN,
    };

    let header = DNSHeader {
        txn_id: random::<u16>(),
        flags: RECURSION_DESIRED,
        num_questions: 1,
        ..Default::default()
    };

    let mut query = header.encode();
    query.extend(question.encode());
    query
}

fn send_query(
    socket: &UdpSocket,
    target_ip: Ipv4Addr,
    domain_name: &str,
    record_type: u16,
) -> DNSPacket {
    socket.connect((target_ip, 53)).unwrap();
    socket
        .send(&build_dns_query(domain_name, record_type))
        .unwrap();

    let mut resp = vec![0; 1024];
    let received = socket.recv(&mut resp).unwrap();

    resp.resize(received, 0);
    let mut buffer = SimpleBuffer::new(resp);
    DNSPacket::decode(&mut buffer)
}

fn lookup_domain(socket: &UdpSocket, domain_name: &str) -> Ipv4Addr {
    let packet = send_query(
        &socket,
        Ipv4Addr::new(8, 8, 8, 8),
        domain_name,
        IPV4_RECORD_TYPE,
    );
    match packet.answers[0].data {
        DNSRecordData::Ipv4(ip) => ip,
        _ => panic!("whoops"),
    }
}

fn resolve(domain_name: &str, record_type: u16) -> Ipv4Addr {
    const ROOT_NAMESERVER: Ipv4Addr = Ipv4Addr::new(198, 41, 0, 4);
    let socket = UdpSocket::bind("0.0.0.0:0").unwrap();
    let mut ns = ROOT_NAMESERVER;
    // println!("top level resolve for domain_name {}", domain_name);
    loop {
        // println!("sending query to {} for domain_name {}", ns, domain_name);
        let packet = send_query(&socket, ns, domain_name, record_type);
        if let Some(r) = packet.answers.iter().find(|ans| ans.is_ipv4()) {
            return r.get_ipv4();
        }

        if let Some(r) = packet.additionals.iter().find(|add| add.is_ipv4()) {
            ns = r.get_ipv4();
            continue;
        }

        if let Some(r) = packet.authorities.iter().find(|ans| ans.is_nameserver()) {
            ns = resolve(&r.get_nameserver(), IPV4_RECORD_TYPE);
            continue;
        }

        panic!("not working");
    }
}

#[derive(Debug, StructOpt)]
struct Opts {
    domain: String,
}

fn main() {
    let opts = Opts::from_args();
    println!("{}", resolve(&opts.domain, IPV4_RECORD_TYPE));
}
