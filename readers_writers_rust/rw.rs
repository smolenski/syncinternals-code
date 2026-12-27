use std::sync::RwLock;

pub trait Rw<T>: Sync { // what every lock in our test can do
    fn new(data: T) -> Self;
    fn with_read(&self, work: impl FnOnce(&T));
    fn with_write(&self, work: impl FnOnce(&mut T));
}

impl<T: Send + Sync> Rw<T> for RwLock<T> {
    fn new(data: T) -> Self { RwLock::new(data) }
    fn with_read(&self, work: impl FnOnce(&T)) { work(&self.read().unwrap()) }
    fn with_write(&self, work: impl FnOnce(&mut T)) { work(&mut self.write().unwrap()) }
}
