use std::*;

fn part_1(input: &Vec<&str>) {
    
}

fn part_2(input: &Vec<&str>) {
    
}

fn main() -> io::Result<()> {
    let file_path = "src/inputs/day.in";
    let input = fs::read_to_string(&file_path)?;
    let inputs: Vec<&str> = input.lines().collect();

    part_1(&inputs);
    part_2(&inputs);

    Ok(())
}