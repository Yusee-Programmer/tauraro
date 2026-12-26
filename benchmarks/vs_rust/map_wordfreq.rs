use std::collections::HashMap;
use std::time::Instant;

fn main() {
    let vocab_n: usize = 4096;
    let mut vocab: Vec<String> = Vec::with_capacity(vocab_n);
    for vi in 0..vocab_n {
        vocab.push(format!("word_{}", vi));
    }

    let t0 = Instant::now();
    let mut freq: HashMap<String, i64> = HashMap::new();
    let mut rng: i64 = 123456789;
    let total_ops = 4_000_000usize;
    for _ in 0..total_ops {
        rng ^= rng << 13;
        rng ^= rng >> 7;
        rng ^= rng << 17;
        let mut idx = rng;
        if idx < 0 {
            idx = -idx;
        }
        let idx = (idx % (vocab_n as i64)) as usize;
        let k = &vocab[idx];
        if let Some(c) = freq.get_mut(k.as_str()) {
            *c += 1;
        } else {
            freq.insert(k.clone(), 1);
        }
    }

    let mut sum_weighted: i64 = 0;
    for ki in 0..vocab_n {
        if let Some(&c) = freq.get(vocab[ki].as_str()) {
            sum_weighted += c * ((ki as i64) % 17 + 1);
        }
    }
    let uniq = freq.len();
    let ms = t0.elapsed().as_millis();
    println!("{}:{}", uniq, sum_weighted);
    println!("TIME_MS:{}", ms);
}
