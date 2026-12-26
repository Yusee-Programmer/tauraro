use std::time::Instant;

fn energy(
    px: &[f64], py: &[f64], pz: &[f64],
    vx: &[f64], vy: &[f64], vz: &[f64],
    m: &[f64], n: usize,
) -> f64 {
    let mut e = 0.0_f64;
    for i in 0..n {
        e += 0.5 * m[i] * (vx[i] * vx[i] + vy[i] * vy[i] + vz[i] * vz[i]);
        for j in (i + 1)..n {
            let dx = px[i] - px[j];
            let dy = py[i] - py[j];
            let dz = pz[i] - pz[j];
            let dist = (dx * dx + dy * dy + dz * dz).sqrt();
            e -= (m[i] * m[j]) / dist;
        }
    }
    e
}

fn main() {
    let n = 5usize;
    let pi = std::f64::consts::PI;
    let sm = 4.0 * pi * pi;
    let days = 365.24_f64;

    let mut px: Vec<f64> = vec![0.0, 4.84143144246472090, 8.34336671824457987, 12.8943695621391310, 15.3796971148509165];
    let mut py = vec![0.0, -1.16032004402742839, 4.12479856412430479, -15.1111514016986312, -25.9193146099879641];
    let mut pz = vec![0.0, -0.103622044471123109, -0.403523417114321381, -0.223307578892655734, 0.179258772950371181];
    let mut vx = vec![0.0, 0.00166007664274403694 * days, -0.00276742510726862411 * days, 0.00296460137564761618 * days, 0.00268067772490389322 * days];
    let mut vy = vec![0.0, 0.00769901118419740425 * days, 0.00499852801234917238 * days, 0.00237847173959480950 * days, 0.00162824170038242295 * days];
    let mut vz = vec![0.0, -0.0000690460016972063023 * days, 0.0000230417297573763929 * days, -0.0000296589568540237556 * days, -0.0000951592254519715870 * days];
    let m = vec![sm, 0.000954791938424326609 * sm, 0.000285885980666130812 * sm, 0.0000436624404335156298 * sm, 0.0000515138902046611451 * sm];

    let (mut pvx, mut pvy, mut pvz) = (0.0, 0.0, 0.0);
    for i in 0..n {
        pvx += vx[i] * m[i];
        pvy += vy[i] * m[i];
        pvz += vz[i] * m[i];
    }
    vx[0] = -pvx / sm;
    vy[0] = -pvy / sm;
    vz[0] = -pvz / sm;

    let t0 = Instant::now();
    let dt = 0.01_f64;
    let steps = 5_000_000usize;
    for _ in 0..steps {
        for i in 0..n {
            for j in (i + 1)..n {
                let dx = px[i] - px[j];
                let dy = py[i] - py[j];
                let dz = pz[i] - pz[j];
                let d2 = dx * dx + dy * dy + dz * dz;
                let mag = dt / (d2 * d2.sqrt());
                let mj = m[j] * mag;
                let mi = m[i] * mag;
                vx[i] -= dx * mj;
                vy[i] -= dy * mj;
                vz[i] -= dz * mj;
                vx[j] += dx * mi;
                vy[j] += dy * mi;
                vz[j] += dz * mi;
            }
        }
        for k in 0..n {
            px[k] += dt * vx[k];
            py[k] += dt * vy[k];
            pz[k] += dt * vz[k];
        }
    }
    let e = energy(&px, &py, &pz, &vx, &vy, &vz, &m, n);
    let ms = t0.elapsed().as_millis();
    let chk = (e * 1_000_000_000.0) as i64;
    println!("{}", chk);
    println!("TIME_MS:{}", ms);
}
