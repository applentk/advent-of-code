use std::*;

fn part_1(input: &Vec<&str>) {
    let s = input[0].chars().collect::<Vec<char>>();
    let mut og = s.clone();

    for _ in 0..40 {
        let mut t = String::new();
        let mut i = 0;

        while i < og.len() {
            let mut cnt = 0;
            let start = og[i];

            while i < og.len() && og[i] == start {
                cnt += 1;
                i += 1;
            }

            t += format!("{cnt}{start}").as_str();
        }

        og = t.chars().collect();
    }

    println!("{}", og.len());
}

fn part_2(input: &Vec<&str>) {
    let s = input[0].chars().collect::<Vec<char>>();
    let mut og = s.clone();

    for _ in 0..50 {
        let mut t = String::new();
        let mut i = 0;

        while i < og.len() {
            let mut cnt = 0;
            let start = og[i];

            while i < og.len() && og[i] == start {
                cnt += 1;
                i += 1;
            }

            t += format!("{cnt}{start}").as_str();
        }

        og = t.chars().collect();
    }

    println!("{}", og.len());
}

fn main() -> io::Result<()> {
    let input = fs::read_to_string("src/bin/day10.in")?;
    let inputs = input
        .lines()
        .collect::<Vec<&str>>();

    part_1(&inputs);
    part_2(&inputs);

    Ok(())
}