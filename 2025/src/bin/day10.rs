use std::{collections::{HashSet, VecDeque}, *};

fn part_1(inputs: &Vec<&str>) {
    let mut ans = 0;

    for t in inputs {
        let token = t.split(" ").collect::<Vec<&str>>();

        let light_str = token
            .first()
            .unwrap()
            .chars()
            .collect::<Vec<char>>();

        let lights = &light_str[1..light_str.len()-1];
        let instructions = &token[1..token.len()-1].iter().map(|x| x.chars().collect::<Vec<char>>()).collect::<Vec<Vec<char>>>();
        
        let mut queue = VecDeque::new();
        let mut visited = HashSet::new();

        let start_state = vec!['.'; lights.len()];
        queue.push_back((start_state, vec![' '], 0));

        while !queue.is_empty() {
            let (state, ins, total) = queue.pop_front().unwrap();
            
            if state == lights {
                ans += total - 1;
                break;
            }

            let mut new_state = state.clone();
            for c in ins.clone().into_iter() {
                if c.is_digit(10) {
                    let index = c.to_digit(10).unwrap() as usize;
                    if new_state[index] == '.' {
                        new_state[index] = '#';
                    } else {
                        new_state[index] = '.'
                    }
                }
            }

            if visited.contains(&new_state) {
                continue;
            }
            visited.insert(new_state.clone());

            for ins in instructions {
                queue.push_back((new_state.clone(), ins.to_vec(), total + 1));
            }
        }
    }

    println!("{ans}");
}


fn part_2(inputs: &Vec<&str>) {
    let mut ans = 0;

    for t in inputs {
        let token = t.split(" ").collect::<Vec<&str>>();

        let req_str = token.last().unwrap();

        let instructions = &token[1..token.len()-1].iter().map(|x| x.chars().collect::<Vec<char>>()).collect::<Vec<Vec<char>>>();
        let req = req_str[1..req_str.len()-1].split(",").map(|x| x.parse::<i32>().unwrap()).collect::<Vec<i32>>();

        let mut queue = VecDeque::new();
        queue.push_back((vec![0; req.len()], vec![' '], 0));

        let mut visited = HashSet::new();

        while !queue.is_empty() {
            let (pressed, ins, total) = queue.pop_front().unwrap();

            let mut new_pressed = pressed.clone();
            for c in ins.clone() {
                if c.is_digit(10) {
                    let index = c.to_digit(10).unwrap() as usize;
                    new_pressed[index] += 1;
                }
            }

            let mut valid = true;
            for i in 0..new_pressed.len() {
                if new_pressed[i] > req[i] {
                    valid = false;
                    break;
                }
            }

            if !valid {
                continue;
            }

            
            if new_pressed == req {
                ans += total;
                break;
            }

            let state = new_pressed.clone();
            if visited.contains(&state) {
                continue;
            }
            visited.insert(state);

            for ins in instructions.clone() {
                queue.push_back((new_pressed.clone(), ins, total + 1));
            }
        }
    }

    println!("{ans}");
}

fn main() -> io::Result<()> {
    let day = 10;

    let example = fs::read_to_string(format!("src/inputs/day{day}.ex"))?;
    let input   = fs::read_to_string(format!("src/inputs/day{day}.in"))?;

    let examples: Vec<&str> = example.lines().collect();
    let inputs: Vec<&str>   = input.lines().collect();

    part_1(&examples);
    part_1(&inputs);

    part_2(&examples);
    part_2(&inputs);

    Ok(())
}