use crate::rw::Rw;
use std::sync::{Condvar, Mutex, RwLock};

#[derive(Default)]
struct State {
    readers: u32,
    waiting_readers: u32,
    waiting_writers: u32,
    tickets: u32, // invited readers, not inside yet
    writing: bool,
}

impl State {
    fn may_read(&self) -> bool { // the rule for a reader without a ticket
        !self.writing && (self.readers + self.tickets == 0 || self.waiting_writers == 0)
    }
}

pub struct Tickets<T> {
    state: Mutex<State>,
    cond_read: Condvar,  // readers sleep here
    cond_write: Condvar, // writers sleep here
    data: RwLock<T>,     // never waits: we only use try_read and try_write
}

impl<T> Tickets<T> {
    fn start_read(&self) {
        let mut s = self.state.lock().unwrap();
        s.waiting_readers += 1;
        while s.tickets == 0 && !s.may_read() {
            s = self.cond_read.wait(s).unwrap();
        }
        s.waiting_readers -= 1;
        s.readers += 1;
        if s.tickets > 0 {
            s.tickets -= 1; // I was invited
        } else if s.waiting_readers > 0 {
            s.tickets = s.waiting_readers; // I am the first: invite the others
            self.cond_read.notify_all();
        }
    }

    fn end_read(&self) {
        let mut s = self.state.lock().unwrap();
        s.readers -= 1;
        if s.readers + s.tickets == 0 {
            self.cond_write.notify_one();
        }
    }

    fn start_write(&self) {
        let mut s = self.state.lock().unwrap();
        s.waiting_writers += 1;
        while s.writing || s.readers + s.tickets > 0 {
            s = self.cond_write.wait(s).unwrap();
        }
        s.waiting_writers -= 1;
        s.writing = true;
    }

    fn end_write(&self) {
        let mut s = self.state.lock().unwrap();
        s.writing = false;
        if s.waiting_readers > 0 {
            self.cond_read.notify_one();
        } else {
            self.cond_write.notify_one();
        }
    }
}

impl<T: Send + Sync> Rw<T> for Tickets<T> {
    fn new(data: T) -> Self {
        Tickets {
            state: Mutex::new(State::default()),
            cond_read: Condvar::new(),
            cond_write: Condvar::new(),
            data: RwLock::new(data),
        }
    }

    fn with_read(&self, work: impl FnOnce(&T)) {
        self.start_read();
        work(&self.data.try_read().unwrap()); // panics if our rules are wrong
        self.end_read();
    }

    fn with_write(&self, work: impl FnOnce(&mut T)) {
        self.start_write();
        work(&mut self.data.try_write().unwrap()); // panics if our rules are wrong
        self.end_write();
    }
}
