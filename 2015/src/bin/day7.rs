use std::{collections::HashMap, fs, io};

fn part_1(input: &String) {
    let a: Vec<Vec<&str>> = input.split("\r\n")
        .collect::<Vec<&str>>()
        .iter()
        .map(|x| x.split(" ").collect::<Vec<&str>>())
        .collect();
    
    fn two_op(l: &str, r: &str, a: &Vec<Vec<&str>>, records: &mut HashMap<String, i32>) -> (i32, i32) {
        let ll = if let Ok(l_num) = l.parse::<i32>() {
            l_num
        } else {
            dfs(l, a, records)
        };
        
        let rr = if let Ok(r_num) = r.parse::<i32>() {
            r_num
        } else {
            dfs(r, a, records)
        };

        records.insert(l.to_string(), ll);
        records.insert(r.to_string(), rr);

        return (ll, rr)
    }

    fn one_op(x: &str, a: &Vec<Vec<&str>>, records: &mut HashMap<String, i32>) -> i32 {
        let y = if let Ok(y_num) = x.parse::<i32>() {
            y_num
        } else {
            dfs(x, a, records)
        };

        records.insert(x.to_string(), y);
        return y
    }
    
    fn dfs(wire: &str, a: &Vec<Vec<&str>>, records: &mut HashMap<String, i32>) -> i32 {
        if records.contains_key(wire) {
            return *records.get(wire).unwrap()
        }
        
        let mut x: &Vec<&str> = &vec![];
        for b in a {
            if wire == b[b.len() - 1] {
                x = b;
                break;
            }
        }

        if x.contains(&"AND") {
            let (l, r) = two_op(x[0], x[2], a, records);
            return l & r;
        } else if x.contains(&"OR") {
            let (l, r) = two_op(x[0], x[2], a, records);
            return l | r;
        } else if x.contains(&"XOR") {
            let (l, r) = two_op(x[0], x[2], a, records);
            return l ^ r;
        } else if x.contains(&"LSHIFT") {
            let (l, r) = two_op(x[0], x[2], a, records);
            return l << r;
        } else if x.contains(&"RSHIFT") {
            let (l, r) = two_op(x[0], x[2], a, records);
            return l >> r;
        } else if x.contains(&"NOT") {
            return !dfs(x[1], a, records)
        } 
        
        let y = one_op(x[0], a, records);
        return y
    }

    let mut records: HashMap<String, i32> = HashMap::new();
    println!("{}", dfs("a", &a, &mut records).rem_euclid(65536));
}

// fn part_2(_input: &String) {
//     From {...} -> b in the input
//     Change {...} to answer from part 1
// }

fn main() -> io::Result<()> {
    let input = fs::read_to_string("src/bin/day7.in")?;
    let input2 = fs::read_to_string("src/bin/day7-2.in")?;

    part_1(&input);
    part_1(&input2);

    Ok(())
}