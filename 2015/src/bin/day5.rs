use std::{collections::{HashMap}, fs, io};

use regex::Regex;

fn part_1(input: &str) {
    let a: Vec<&str> = input.split("\r\n").collect();
    let mut ans = 0;

    for s in a {
        if s.contains("ab") || s.contains("cd") || s.contains("pq") || s.contains("xy") {
            continue;
        }
        
        let mut vowels: HashMap<char, i32> = HashMap::new();
        for c in s.chars() {
            if vec!['a', 'e', 'i', 'o', 'u'].contains(&c) {
                if !vowels.contains_key(&c) {
                    vowels.insert(c, 0);
                }
                vowels.insert(c, vowels[&c] + 1);
            }
        }

        if vowels.values().sum::<i32>() < 3 {
            continue;
        }

        let mut have_con = false;
        for c in 'a'..='z' {
            if s.contains(&format!("{}{}", c, c)) {
                have_con = true;
                break;
            }
        }

        if !have_con {
            continue;
        }

        ans += 1
    }

    println!("{ans}");
}

fn part_2(input: &str) {
    let a: Vec<&str> = input.split("\r\n").collect();
    let mut ans = 0;

    for s in a {
        let mut have_p2 = false;
        for c in 'a'..='z' {
            let re = Regex::new(format!("{c}[a-z]{c}").as_str()).unwrap();
            if re.is_match(s) {
                have_p2 = true;
                break;
            }
        }

        if !have_p2 {
            continue;
        }

        let mut mp: HashMap<String, i32> = HashMap::new();
        for i in 'a'..='z' {
            for j in 'a'..='z' {
                let t = i.to_string() + j.to_string().as_str();
                let mut k = 0;
                while k < s.len()-1 {
                    if s.chars().nth(k).unwrap() == i && s.chars().nth(k+1).unwrap() == j {
                        *mp.entry(t.clone()).or_insert(0) += 1;

                        if i == j {
                            k += 1;
                        }
                    }
                    
                    k += 1;
                }
            }
        }

        if !mp.values().any(|x| *x >= 2) {
            continue;
        }
        
        // println!("{} {:?}", s, mp);

        ans += 1
    }

    println!("{ans}");
}

fn main() -> io::Result<()> {
    let input = fs::read_to_string("src/bin/day5.in")?;

    part_1(&input);
    part_2(&input);

    Ok(())
}