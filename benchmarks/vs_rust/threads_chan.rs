use std::sync::mpsc;
use std::thread;
use std::time::Instant;

fn main() {
    let per_prod: i64 = 200_000;
    let n_prod: i64 = 3;
    let total_msgs = per_prod * n_prod;

    let t0 = Instant::now();
    let (tx, rx) = mpsc::sync_channel::<i64>(256);
    let mut handles = Vec::with_capacity(n_prod as usize);
    for p in 0..n_prod {
        let tx_c = tx.clone();
        let base = (p + 1) * 1000;
        handles.push(thread::spawn(move || {
            for i in 0..per_prod {
                tx_c.send(base + (i % 1000)).unwrap();
            }
        }));
    }
    drop(tx);

    let mut seen: i64 = 0;
    let mut sum: i64 = 0;
    while seen < total_msgs {
        sum += rx.recv().unwrap();
        seen += 1;
    }
    for h in handles {
        h.join().unwrap();
    }
    let ms = t0.elapsed().as_millis();
    println!("{}:{}", seen, sum);
    println!("TIME_MS:{}", ms);
}
