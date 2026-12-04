use std::{fs::File, io::{BufRead, BufReader}, iter};



fn do_it(code: &[u8], try_inst: &mut Vec<u8>) -> usize {
    let code_length = code.len();

    (1..code_length).find_map(|try_length| {
        try_inst.clear();
        try_inst.extend_from_slice(&code[..try_length]);

        code[try_length..].chunks(try_length).all(|code_part| {
            iter::zip(try_inst.iter_mut(), code_part).all(|(t, c)| {
                if *t == b'?' {
                    *t = *c;
                    true
                } else {
                    *c == b'?' || *t == *c
                }
            })
        }).then_some(try_length)
    }).unwrap_or(code_length)
}

fn main() {
    let mut codes = Vec::new();
    let mut code_lengths = Vec::new();

    {
        let f = File::open("inp.txt").unwrap();
        let mut r = BufReader::new(f);
    
        loop {
            let read = r.read_until(b'\n', &mut codes).unwrap();
            if read == 0 {
                break;
            }

            if codes.ends_with(&[b'\n']) {
                codes.pop();
                code_lengths.push(read - 1);
            } else {
                code_lengths.push(read);
            }
        }
    }

    let mut try_inst = Vec::new();

    let count = code_lengths.iter()
        .scan(0, |start, code_length| {
            let code_start = *start;
            *start += code_length;

            Some((code_start, *code_length))
        })
        .map(|(code_start, code_length)| do_it(&codes[code_start..(code_start + code_length)], &mut try_inst))
        .sum::<usize>();

    println!("a {}", count);

    let count = do_it(&codes, &mut try_inst);

    println!("b {}", count);
}
