use std::{fs, io};

fn part_1(input: &Vec<&str>) {
    let mut ans = 0;

    for s in input {
        let t = s.chars().collect::<Vec<char>>();

        let mut neg = 0;
        let mut i = 1;

        while i < s.len()-1 {
            neg += 1;

            if t[i] != '\\' {
                i += 1;
                continue;
            }

            if t[i+1] == 'x' {
                i += 4
            } else {
                i += 2;
            }
        }

        ans += s.len() - neg;
    }

    println!("{ans}");
}

fn part_2(input: &Vec<&str>) {
    let mut ans = 0;

    for s in input {
        let t = s.chars().collect::<Vec<char>>();
        let mut i = 0;
        
        let mut new_len = t.len();

        while i < s.len() {
            if t[i] == '\\' || t[i] == '\"' {
                new_len += 1;
            }
            i += 1;
        }

        ans += new_len + 2 - t.len();
    }

    println!("{ans}");
}

fn main() -> io::Result<()> {
    let input = fs::read_to_string("src/bin/day8.in")?;
    let inputs = input
        .lines()
        .collect::<Vec<&str>>();

    part_1(&inputs);
    part_2(&inputs);

    Ok(())
}