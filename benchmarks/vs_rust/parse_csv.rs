use std::time::Instant;

fn main() {
    let cats = ["alpha", "beta", "gamma", "delta"];
    let rows = 600_000usize;
    let mut parts: Vec<String> = Vec::with_capacity(rows);
    let mut rng: i64 = 987654321;
    for ri in 0..rows {
        rng ^= rng << 13;
        rng ^= rng >> 7;
        rng ^= rng << 17;
        let mut r = rng;
        if r < 0 {
            r = -r;
        }
        let cat = cats[(r % 4) as usize];
        let v1 = r % 10000;
        let v2 = (r / 10000) % 1000;
        let fl = r % 2;
        parts.push(format!("{},{},{},{},{}", ri, cat, v1, v2, fl));
    }
    let csv = parts.join("\n");

    let t0 = Instant::now();
    let mut count: i64 = 0;
    let mut alpha_cnt: i64 = 0;
    let mut sum_a: i64 = 0;
    let mut sum_b: i64 = 0;
    for line in csv.split('\n') {
        if !line.is_empty() {
            let fields: Vec<&str> = line.split(',').collect();
            if fields.len() == 5 {
                let cat = fields[1];
                let v1: i64 = fields[2].parse().unwrap();
                let v2: i64 = fields[3].parse().unwrap();
                let fl: i64 = fields[4].parse().unwrap();
                count += 1;
                if cat == "alpha" {
                    alpha_cnt += 1;
                }
                if fl == 1 {
                    sum_a += v1 * 3 + v2;
                } else {
                    sum_b += v1 - v2;
                }
            }
        }
    }
    let ms = t0.elapsed().as_millis();
    println!("{}:{}:{}:{}", count, alpha_cnt, sum_a, sum_b);
    println!("TIME_MS:{}", ms);
}
