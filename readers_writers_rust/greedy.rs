mod handoff;
mod rw;
mod tickets;
use handoff::Handoff;
use rw::Rw;
use std::sync::RwLock;
use std::thread;
use std::time::{Duration, Instant};
use tickets::Tickets;

fn work(ms: u64) { thread::sleep(Duration::from_millis(ms)); } // simulates work

fn test<L: Rw<()>>(name: &str) {
    println!("{name}");
    let lock = L::new(());
    let start = Instant::now();
    thread::scope(|s| {
        s.spawn(|| while start.elapsed().as_millis() < 2000 {
            lock.with_write(|_| work(50)); // no break: it comes back at once
        });
        work(20);
        let came = Instant::now();
        lock.with_read(|_| println!("reader waits, greedy writer:  {} ms", came.elapsed().as_millis()));
    });

    let start = Instant::now(); // the same with swapped roles
    thread::scope(|s| {
        s.spawn(|| while start.elapsed().as_millis() < 2000 {
            lock.with_read(|_| work(50));
        });
        work(20);
        let came = Instant::now();
        lock.with_write(|_| println!("writer waits, greedy reader:  {} ms", came.elapsed().as_millis()));
    });
}

fn main() {
    test::<RwLock<()>>("std::sync::RwLock");
    test::<Tickets<()>>("tickets");
    test::<Handoff<()>>("handoff");
}
