use std::{fs, io};

fn part_1(input: &String) {
    let mut sum = 0;
    let mut is_negative = false;

    let mut tmp = String::new();
    for c in input.chars() {
        if c.is_numeric()  {
            tmp.push(c);
        } else if c == '-' {
            is_negative = true;
        } else {
            if let Ok(num) = tmp.parse::<i32>() {
                if is_negative {
                    sum -= num;
                } else {
                    sum += num;
                }
                is_negative = false;
                tmp.clear();
            }
        }
    }

    if let Ok(num) = tmp.parse::<i32>() {
        if is_negative {
            sum -= num;
        } else {
            sum += num;
        }
        tmp.clear();
    }

    println!("{sum}");
}

fn part_2(input: &String) {
    
}

fn main() -> io::Result<()> {
    let input = fs::read_to_string("src/bin/day12.in")?;

    part_1(&input);
    part_2(&input);

    Ok(())
}