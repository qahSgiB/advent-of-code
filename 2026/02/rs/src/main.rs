use std::{fs::File, io::{BufReader, Read}};



fn main() {
    let waypoints = b"roygbv";

    let waypoint_count = waypoints.len();

    let q_min = *waypoints.iter().min().unwrap();
    let q_max = *waypoints.iter().max().unwrap();
    let mut q_to_num = vec![0u8; (q_max - q_min + 1) as usize];

    for (waypoint_n, waypoint) in waypoints.iter().enumerate() {
        q_to_num[(*waypoint - q_min) as usize] = waypoint_n as u8;
    }

    let program;

    {
        let f = File::open("inp.txt").unwrap();
        let r = BufReader::new(f);
    
        program = r.bytes().map(Result::unwrap).filter(|&b| b != b'\n').map(|b| q_to_num[(b - q_min) as usize]).collect::<Vec<_>>();
    }

    let mut q_next = vec![0; waypoint_count * waypoint_count];

    for (from, q_next_from) in q_next.chunks_exact_mut(waypoint_count).enumerate() {
        let mut it = 1..=waypoint_count;
        let mut next = || it.next().unwrap();

        q_next_from[(from + 1)..].fill_with(&mut next);
        q_next_from[..=from].fill_with(&mut next);
    }

    let mut dist = q_next[program[0] as usize];
    dist += program.windows(2).map(|p| q_next[(p[0] as usize) * waypoint_count + (p[1] as usize)]).sum::<usize>();

    println!("a {}", dist);

    let mut counter = vec![0; waypoint_count];

    program.iter().for_each(|&w| counter[w as usize] += 1);
    
    let mut dist = 1;
    let mut zero_count = 0;

    for &count in counter.iter() {
        if count == 0 {
            zero_count += 1;
        } else {
            dist += waypoint_count - 1 - zero_count;
            zero_count = 0;

            dist += (count - 1) * waypoint_count;
        }
    }

    println!("b {}", dist);
}
