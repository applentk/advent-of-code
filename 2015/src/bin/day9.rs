use std::{cmp, collections::{HashMap, HashSet}, fs, io};

fn dfs1(all_city: &HashSet<&str>, dist: &HashMap<(&str, &str), i32>, vst: HashSet<&str>, last: &&str) -> i32 {
    let mut best = i32::MAX;

    for city in all_city {
        if !vst.contains(city) {
            let mut new_vst = vst.clone();
            new_vst.insert(city);

            let mut x = dfs1(&all_city, &dist, new_vst, &city);
            if *last != "" {
                x += dist.get(&(last, city)).unwrap();
            }

            best = cmp::min(best, x);
        }
    }

    if best == i32::MAX { 0 } else { best } 
}
    
fn part_1(input: &Vec<&str>) {
    let mut st: HashSet<&str> = HashSet::new();
    let mut dist: HashMap<(&str, &str), i32> = HashMap::new();

    for s in input {
        let [u, v, w] = s
            .split(" ")
            .collect::<Vec<&str>>()
            .try_into()
            .unwrap();
        
        st.insert(u);
        st.insert(v);

        dist.insert((u, v), w.parse::<i32>().unwrap());
        dist.insert((v, u), w.parse::<i32>().unwrap());
    }
    
    println!("{}", dfs1(&st, &dist, HashSet::new(), &""));
}

fn dfs2(all_city: &HashSet<&str>, dist: &HashMap<(&str, &str), i32>, vst: HashSet<&str>, last: &&str) -> i32 {
    let mut best = i32::MIN;

    for city in all_city {
        if !vst.contains(city) {
            let mut new_vst = vst.clone();
            new_vst.insert(city);

            let mut x = dfs2(&all_city, &dist, new_vst, &city);
            if *last != "" {
                x += dist.get(&(last, city)).unwrap();
            }

            best = cmp::max(best, x);
        }
    }

    if best == i32::MIN { 0 } else { best } 
}

fn part_2(input: &Vec<&str>) {
    let mut st: HashSet<&str> = HashSet::new();
    let mut dist: HashMap<(&str, &str), i32> = HashMap::new();

    for s in input {
        let [u, v, w] = s
            .split(" ")
            .collect::<Vec<&str>>()
            .try_into()
            .unwrap();
        
        st.insert(u);
        st.insert(v);

        dist.insert((u, v), w.parse::<i32>().unwrap());
        dist.insert((v, u), w.parse::<i32>().unwrap());
    }
    
    println!("{}", dfs2(&st, &dist, HashSet::new(), &""));
}

fn main() -> io::Result<()> {
    let input = fs::read_to_string("src/bin/day9.in")?;
    let inputs = input
        .lines()
        .collect::<Vec<&str>>();

    part_1(&inputs);
    part_2(&inputs);

    Ok(())
}