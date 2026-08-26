use std::*;

#[derive(Clone, Debug)]
struct Shape {
    data: Vec<Vec<char>>
}

impl Shape {
    fn rotate_cw_90(&mut self) {
        let rows = self.data.len();
        let cols = self.data[0].len();

        self.data = 
            (0..cols).map(|col| {
                (0..rows)
                    .map(|row| self.data[row][col])
                    .collect::<Vec<char>>()
            })
            .collect::<Vec<Vec<char>>>();

        for i in 0..self.data.len() {
            let mut rv = self.data[i].clone();
            rv.reverse();
            self.data[i] = rv;
        }
    }
}

fn part_1(input: &String) {
    let mut token = input.split("\r\n\r\n").collect::<Vec<_>>();
    
    let grids = token
        .pop()
        .unwrap()
        .lines()
        .collect::<Vec<_>>();
    
    let mut shapes = vec![];
    for t in token {
        let datas = &t.lines().collect::<Vec<_>>()[1..];
        let data = datas
            .iter()
            .map(|x| x.chars().collect::<Vec<char>>())
            .collect::<Vec<Vec<char>>>();
        
        let shape_t = Shape { data }; 
        let mut shape_r = shape_t.clone();
        shape_r.rotate_cw_90();

        let mut shape_b = shape_r.clone();
        shape_b.rotate_cw_90();

        let mut shape_l = shape_b.clone();
        shape_l.rotate_cw_90();

        shapes.push((shape_t, shape_r, shape_b, shape_l));
    }

    for grid in grids {
        let mut k = grid.split(" ");
        let size = k.next();

    }
}

fn part_2(input: &String) {
    
}

fn main() -> io::Result<()> {
    let file_path = "src/inputs/day12.in";
    let input = fs::read_to_string(&file_path)?;

    part_1(&input);
    part_2(&input);

    Ok(())
}