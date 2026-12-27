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

#[derive(Clone, Copy)]
enum Kind { Reader, Writer }

fn use_lock<L: Rw<()>>(lock: &L, kind: Kind, job: impl FnOnce()) {
    match kind {
        Kind::Reader => lock.with_read(|_| job()),
        Kind::Writer => lock.with_write(|_| job()),
    }
}

fn only_readers<L: Rw<()>>() -> u128 { // 5 readers come together
    let lock = L::new(());
    let start = Instant::now();
    thread::scope(|s| {
        for _ in 0..5 {
            s.spawn(|| use_lock(&lock, Kind::Reader, || work(100)));
        }
    });
    start.elapsed().as_millis()
}

// 3 threads come again and again, for 2 seconds; how long does one guest of the other kind wait?
fn guest_waits<L: Rw<()>>(crowd: Kind, guest: Kind) -> u128 {
    let lock = &L::new(());
    let start = Instant::now();
    let mut waited = 0;
    thread::scope(|s| {
        for i in 0..3 {
            s.spawn(move || {
                work(20 * i); // so they do not come at the same time
                while start.elapsed().as_millis() < 2000 {
                    use_lock(lock, crowd, || work(50));
                    work(10);
                }
            });
        }
        work(120);
        let came = Instant::now();
        use_lock(lock, guest, || waited = came.elapsed().as_millis());
    });
    waited
}

fn test<L: Rw<()>>(name: &str) {
    println!("{name}");
    println!("5 readers, 100 ms each:       {} ms", only_readers::<L>());
    println!("writer waits, busy readers:   {} ms", guest_waits::<L>(Kind::Reader, Kind::Writer));
    println!("reader waits, busy writers:   {} ms", guest_waits::<L>(Kind::Writer, Kind::Reader));
}

fn main() {
    test::<RwLock<()>>("std::sync::RwLock");
    test::<Tickets<()>>("tickets");
    test::<Handoff<()>>("handoff");
}
