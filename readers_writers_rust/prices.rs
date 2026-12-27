use std::collections::HashMap;
use std::sync::RwLock;
use std::thread;

struct Prices {
    map: RwLock<HashMap<String, i32>>, // the data lives inside the lock
}

impl Prices {
    fn get(&self, name: &str) -> i32 {
        let map = self.map.read().unwrap(); // reader: together with other readers
        *map.get(name).unwrap_or(&0)
    }

    fn set(&self, name: &str, price: i32) {
        let mut map = self.map.write().unwrap(); // writer: alone
        map.insert(name.to_string(), price);
    }
}

fn main() {
    let p = Prices { map: RwLock::new(HashMap::new()) };
    p.set("tea", 3);
    thread::scope(|s| {
        s.spawn(|| p.set("coffee", 5));
        s.spawn(|| p.get("tea"));
        s.spawn(|| p.get("tea"));
    });
    println!("tea {}, coffee {}", p.get("tea"), p.get("coffee"));
}
