use std::collections::HashMap;
use std::sync::RwLock;

fn main() {
    let prices = RwLock::new(HashMap::from([("tea", 3)]));

    match prices.read().unwrap().get("coffee") { // the read lock lives until the end of match
        Some(price) => println!("coffee {price}"),
        None => {
            println!("no coffee, let's add it");
            prices.write().unwrap().insert("coffee", 5); // WRONG: we are still reading
        }
    }
    println!("done");
}
