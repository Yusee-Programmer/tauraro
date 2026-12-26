use std::sync::{Arc, Mutex};
use std::thread;
use std::time::Instant;

fn main() {
    let iters: i64 = 250_000;
    let t0 = Instant::now();
    let counter = Arc::new(Mutex::new(0_i64));
    let mut handles = Vec::with_capacity(4);
    for _ in 0..4 {
        let c = Arc::clone(&counter);
        handles.push(thread::spawn(move || {
            for i in 0..iters {
                let mut g = c.lock().unwrap();
                *g += (i & 3) + 1;
            }
        }));
    }
    for h in handles {
        h.join().unwrap();
    }
    let final_v = *counter.lock().unwrap();
    let ms = t0.elapsed().as_millis();
    println!("{}", final_v);
    println!("TIME_MS:{}", ms);
}
