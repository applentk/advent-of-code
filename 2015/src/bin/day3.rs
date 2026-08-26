use std::{collections::HashSet, fs, io};

fn part_1(input: &String) {
    let mut st: HashSet<(i32, i32)> = HashSet::new();
    
    let mut point = (0, 0);
    
    st.insert(point);

    for c in input.chars() {
        match c {
            '>' => point.1 += 1,
            '<' => point.1 -= 1,
            '^' => point.0 -= 1,
            'v' => point.0 += 1,
            _ => print!("")
        }
        st.insert(point);
    }

    println!("{}", st.len());
}

fn part_2(input: &String) {
    let mut st: HashSet<(i32, i32)> = HashSet::new();
    
    let mut point_s = (0, 0);
    let mut point_r = (0, 0);
    
    st.insert(point_s);

    for (i, c) in input.chars().enumerate() {
        let point: &mut (i32, i32);
        if i % 2 == 0 {
            point = &mut point_s;
        } else {
            point = &mut point_r;
        }

        match c {
            '>' => (*point).1 += 1,
            '<' => (*point).1 -= 1,
            '^' => (*point).0 -= 1,
            'v' => (*point).0 += 1,
            _ => print!("")
        }
        
        st.insert(*point);
    }

    println!("{}", st.len());
}

fn main() -> io::Result<()> {
    let input = fs::read_to_string("src/bin/day3.in")?;

    part_1(&input);
    part_2(&input);

    Ok(())
}