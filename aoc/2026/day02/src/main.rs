use std::collections::HashMap;

fn idx_lookup(c: char) -> usize {
    match c {
        'r' => 0,
        'o' => 1,
        'y' => 2,
        'g' => 3,
        'b' => 4,
        'v' => 5,
        _ => unreachable!(),
    }
}

fn distance_to(from: char, to: char) -> usize {
    let from_idx = idx_lookup(from);
    let to_idx = idx_lookup(to);
    if to_idx <= from_idx {
        (to_idx + 6) - from_idx
    } else {
        to_idx - from_idx
    }
}

fn calculate_distance(program: &str) -> usize {
    distance_to('r', program.chars().next().unwrap())
        + program
            .chars()
            .zip(program.chars().skip(1))
            .map(|(from, to)| distance_to(from, to))
            .sum::<usize>()
}

fn maximize_distance(program: &str) -> usize {
    let mut counts: HashMap<char, usize> = HashMap::new();
    for c in program.chars() {
        *counts.entry(c).or_insert(0) += 1;
    }

    let mut total = 0;
    let mut transition: usize = 6;
    for c in "rvbgyo".chars() {
        if !counts.contains_key(&c) {
            transition -= 1;
            continue;
        }
        total += transition;
        total += (counts.get(&c).unwrap() - 1) * 6;
        transition = 5;
    }

    total
}

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let program = std::io::stdin()
        .lines()
        .next()
        .ok_or(std::io::Error::other("no input"))??;

    println!("part 1: {}", calculate_distance(&program));
    println!("part 2: {}", maximize_distance(&program));
    Ok(())
}
