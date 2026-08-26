use std::{fs, io};

fn part_1(input: &String) {
    let mut floor = 0;
    for c in input.chars() {
        if c == '(' {
            floor += 1;
        } else {
            floor -= 1;
        }
    }

    println!("{floor}");
}

fn part_2(input: &String) {
    let mut floor = 0;
    let mut ans = 0;

    for (i, c) in input.chars().enumerate() {
        if c == '(' {
            floor += 1;
        } else {
            floor -= 1;
        }

        if floor == -1 {
            ans = i + 1;
            break;
        }
    }

    println!("{ans}");
}

fn main() -> io::Result<()> {
    let input = fs::read_to_string("src/bin/day1.in")?;

    part_1(&input);
    part_2(&input);

    Ok(())
}