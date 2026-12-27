mod handoff;
mod rw;
mod tickets;
use handoff::Handoff;
use rw::Rw;
use std::sync::RwLock;
use std::sync::atomic::{AtomicU32, Ordering};
use std::thread;
use tickets::Tickets;

const N: u32 = 20_000; // operations per thread

fn check<L: Rw<(u32, u32)>>(name: &str) {
    let lock = L::new((0, 0)); // writers keep the two numbers equal
    let bad = AtomicU32::new(0);
    thread::scope(|s| {
        for _ in 0..4 {
            s.spawn(|| for _ in 0..N {
                lock.with_write(|d| { d.0 += 1; d.1 += 1; });
            });
            s.spawn(|| for _ in 0..N {
                lock.with_read(|d| if d.0 != d.1 { bad.fetch_add(1, Ordering::Relaxed); });
            });
        }
    });
    let bad = bad.into_inner();
    lock.with_read(|d| println!("{name}: writes: {} of {}, bad reads: {bad}", d.0, 4 * N));
}

fn main() {
    check::<RwLock<(u32, u32)>>("std::sync::RwLock");
    check::<Tickets<(u32, u32)>>("tickets");
    check::<Handoff<(u32, u32)>>("handoff");
}
