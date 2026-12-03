use std::{cmp, fs::File, io::{BufReader, Read}};

fn main() {
    let mut size = 0;
    let mut forest = Vec::new();

    {
        let f = File::open("inp.txt").unwrap();
        let r = BufReader::new(f);
    
        for (i, b) in r.bytes().map(Result::unwrap).enumerate() {
            if b == b'\n' {
                if size == 0 {
                    size = i;
                }
            } else {
                forest.push(b == b'#');
            }

        };
    }

    let size = size;
    let forest = forest;

    let mut count = 0;

    for (y, row) in forest.chunks_exact(size).enumerate() {
        for (x, tree) in row.iter().enumerate() {
            if !tree { continue; }

            let max_d = cmp::min(size - x, size - y);

            for d in 1..max_d {
                let y_d_start = (y + d) * size;
                let row_d = &forest[y_d_start..(y_d_start + size)];

                if row[x + d] && row_d[x] && row_d[x + d] {
                    count += 1;
                }
            }
        }
    }

    println!("a {}", count);

    let trees = forest
        .chunks_exact(size)
        .enumerate()
        .flat_map(|(y, row)| row.iter()
            .enumerate()
            .filter_map(move |(x, &tree)| tree.then_some((x as isize, y as isize))))
        .collect::<Vec<_>>();

    let mut count = 0;

    let size_i = size as isize;

    let tree_at = |x: isize, y: isize| 0 <= x && x < size_i && 0 <= y && y < size_i && forest[(y * size_i + x) as usize];

    for (index1, &(x1, y1)) in trees.iter().enumerate() {
        for &(x2, y2) in trees.iter().skip(index1 + 1) {
            let dx = x2 - x1;
            let dy = y2 - y1;

            if tree_at(x1 + dy, y1 - dx) && tree_at(x2 + dy, y2 - dx) {
                count += 1;
            }

            if tree_at(x1 - dy, y1 + dx) && tree_at(x2 - dy, y2 + dx) {
                count += 1;
            }
        }
    }

    count /= 4;

    println!("b {}", count);
}
