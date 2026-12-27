use std::collections::HashMap;
use std::sync::RwLock;

fn main() {
    let prices = RwLock::new(HashMap::from([("tea", 3)]));

    let found = prices.read().unwrap().get("coffee").copied(); // the read lock ends here
    match found {
        Some(price) => println!("coffee {price}"),
        None => {
            println!("no coffee, let's add it");
            prices.write().unwrap().entry("coffee").or_insert(5); // somebody could add it before us
        }
    }
    println!("done");
}
