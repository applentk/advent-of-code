use std::{fs, io};

fn part_1(input: &String) {
    let a: Vec<&str> = input.split("\r\n").collect();
    for line in a {
        let [ins, u, v]: [&str; 3] = line.split(" ")
            .collect::<Vec<&str>>()
            .try_into()
            .unwrap();

        if ins == "toggle" {
            
        } else if ins == "on" {
            
        } else {

        }
    } 
}

fn part_2(input: &String) {

}

fn main() -> io::Result<()> {
    let input = fs::read_to_string("src/bin/day6.in")?;

    part_1(&input);
    part_2(&input);

    Ok(())
}