use std::{fs, io};
use md5::{Md5, Digest};

fn part_1(input: &String) {
    let mut num = 0;

    let is_right = |input: &String| -> bool {
        let mut hasher = Md5::new();

        hasher.update(input.as_bytes());
        let result = &hasher.finalize();
        let hex_string = format!("{:x}", result);

        hex_string.starts_with("00000")
    };

    while !is_right(&String::from(input.to_owned() + &num.to_string())) {
        num += 1
    }

    println!("{num}");
}

fn part_2(input: &String) {
    let mut num: i64 = 0;

    let is_right = |input: &String| {
        let mut hasher = Md5::new();

        hasher.update(input.as_bytes());
        let result = &hasher.finalize();
        let hex_string = format!("{:x}", result);

        hex_string.starts_with("000000")
    };

    while !is_right(&String::from(input.to_owned() + &num.to_string())) {
        num += 1;
    }

    println!("{num}");
}

fn main() -> io::Result<()> {
    let input = fs::read_to_string("src/bin/day4.in")?;

    part_1(&input);
    part_2(&input);

    Ok(())
}