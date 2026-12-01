use std::{fs::File, io::{BufRead, BufReader}};



fn max_with_filter(counter: &[usize], filter: impl Fn(usize, usize) -> bool) -> usize {
    counter.iter().enumerate().filter(|&(n, &count)| filter(n, count)).max_by_key(|&(_, count)| count).unwrap().0
}

fn min_with_filter(counter: &[usize], filter: impl Fn(usize, usize) -> bool) -> usize {
    counter.iter().enumerate().filter(|&(n, &count)| filter(n, count)).min_by_key(|&(_, count)| count).unwrap().0
}



fn main() {
    // # load the input
    let f = File::open("inp.txt").unwrap();
    let mut r = BufReader::new(f);

    let mut line = String::with_capacity(5);

    let mut counter = [0usize; 10000];

    while r.read_line(&mut line).unwrap() > 0 {
        if line.ends_with('\n') {
            line.pop();
        }

        let n = line.parse::<usize>().unwrap();
        counter[n] += 1;

        line.clear();
    }

    // # part a
    let top1 = max_with_filter(&counter, |_, _| true);
    let top2 = max_with_filter(&counter, |n, _| n != top1);
    let top3 = max_with_filter(&counter, |n, _| n != top1 && n != top2);

    println!("a {}", top1 * top2 * top3);

    // # part b
    let top1 = min_with_filter(&counter, |_, count| count != 0);
    let top2 = min_with_filter(&counter, |n, count| count != 0 && n != top1);
    let top3 = min_with_filter(&counter, |n, count| count != 0 && n != top1 && n != top2);

    println!("a {}", top1 * top2 * top3);
}
