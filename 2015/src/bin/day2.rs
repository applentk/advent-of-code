use std::{fs, io};

fn part_1(input: &String) {
    let a: Vec<&str> = input.split("\r\n").collect();

    let mut ans = 0;
    for line in a {
        let mut b = line.split("x")
            .map(|s| s.parse::<i32>().unwrap_or(0))
            .collect::<Vec<i32>>();
        
        let c = b.clone();
        let [l, w, h] = c
            .try_into()
            .unwrap();

        b.sort();
        ans += 2*l*w + 2*w*h + 2*h*l + b[0]*b[1];
    }

    println!("{ans}");
}

fn part_2(input: &String) {
    let a: Vec<&str> = input.split("\r\n").collect();

    let mut ans = 0;
    for line in a {
        let mut b = line.split("x")
            .map(|s| s.parse::<i64>().unwrap_or(0))
            .collect::<Vec<i64>>();
        
        let c = b.clone();
        let [l, w, h] = c
            .try_into()
            .unwrap();

        b.sort();
        ans += l*w*h + b[0]*2+b[1]*2;
    }

    println!("{ans}");
}

fn main() -> io::Result<()> {
    // let input = String::from("2x3x4");
    let input = fs::read_to_string("src/bin/day2.in")?;

    part_1(&input);
    part_2(&input);

    Ok(())
}