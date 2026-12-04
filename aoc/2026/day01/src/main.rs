use std::collections::HashMap;

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let mut counts: HashMap<usize, usize> = HashMap::new();
    for line in std::io::stdin().lines() {
        let value = line?.parse::<usize>()?;
        *counts.entry(value).or_default() += 1;
    }

    // part 1
    let mut sorted: Vec<(&usize, &usize)> = counts.iter().collect();
    sorted.sort_by_key(|&(_, count)| count);

    let size = sorted.len();
    println!(
        "part 1: {}",
        sorted[size - 1].0 * sorted[size - 2].0 * sorted[size - 3].0
    );
    println!("part 2: {}", sorted[0].0 * sorted[1].0 * sorted[2].0);

    Ok(())
}
