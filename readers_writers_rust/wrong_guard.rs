use std::sync::RwLock;

fn main() {
    let price = RwLock::new(3);
    let guard = price.read().unwrap(); // we only have the read lock
    *guard = 5;                        // WRONG: a reader must not write
}
