// Fair Rust for dict_borrow: the same hash family as Tauraro's Dict (FNV-1a, not DoS-resistant,
// instead of std's SipHash) and the idiomatic value walk (`d.values()`), since tauraroc lowers
// `for k in d.keys(): d.get(k)` to a direct node read with no second lookup.
// dict_borrow.rs (SipHash + a lookup per key) measures std's defaults instead.
use std::collections::HashMap;
use std::hash::{BuildHasherDefault, Hasher};
use std::hint::black_box;
use std::time::Instant;
#[derive(Default)]
struct Fnv(u64);
impl Hasher for Fnv {
    fn finish(&self) -> u64 { self.0 }
    fn write(&mut self, bytes: &[u8]) {
        let mut h = if self.0 == 0 { 0xcbf29ce484222325 } else { self.0 };
        for b in bytes { h ^= *b as u64; h = h.wrapping_mul(0x100000001b3); }
        self.0 = h;
    }
}
type FnvMap<K, V> = HashMap<K, V, BuildHasherDefault<Fnv>>;
#[inline(never)]
fn sum_lens(d: &FnvMap<String, String>) -> u64 {
    let mut s: u64 = 0;
    for v in d.values() { s += v.len() as u64; }
    s
}
fn main() {
    let mut d: FnvMap<String, String> = FnvMap::default();
    d.insert("alpha".to_string(), "hello".to_string());
    d.insert("beta".to_string(), "world".to_string());
    d.insert("gamma".to_string(), "tauraro".to_string());
    d.insert("delta".to_string(), "zerocopy".to_string());
    let mut total: u64 = 0;
    let start = Instant::now();
    for _ in 0..1_000_000 { total += sum_lens(black_box(&d)); }
    let ms = start.elapsed().as_millis();
    println!("{}", total);
    println!("TIME_MS:{}", ms);
    black_box(total);
}
