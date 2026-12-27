use crate::rw::Rw;
use std::sync::{Condvar, Mutex, RwLock};

#[derive(Default)]
struct State {
    readers: u32,
    waiting_readers: u32,
    waiting_writers: u32,
    read_tickets: u32,  // invited readers, not inside yet
    write_ticket: bool, // an invited writer, not inside yet
    writing: bool,
}

pub struct Handoff<T> {
    state: Mutex<State>,
    cond_read: Condvar,  // readers sleep here
    cond_write: Condvar, // writers sleep here
    data: RwLock<T>,     // never waits: we only use try_read and try_write
}

impl<T> Handoff<T> {
    fn start_read(&self) {
        let mut s = self.state.lock().unwrap();
        if s.writing || s.write_ticket || (s.waiting_writers > 0 && s.read_tickets == 0) {
            s.waiting_readers += 1;
            while s.read_tickets == 0 {
                s = self.cond_read.wait(s).unwrap();
            }
            s.waiting_readers -= 1;
            s.read_tickets -= 1; // I was invited
        }
        s.readers += 1;
    }

    fn end_read(&self) {
        let mut s = self.state.lock().unwrap();
        s.readers -= 1;
        if s.readers + s.read_tickets == 0 && s.waiting_writers > 0 {
            s.write_ticket = true; // the last reader invites one writer
            self.cond_write.notify_one();
        }
    }

    fn start_write(&self) {
        let mut s = self.state.lock().unwrap();
        if s.writing || s.write_ticket || s.readers + s.read_tickets > 0 {
            s.waiting_writers += 1;
            loop {
                s = self.cond_write.wait(s).unwrap(); // first sleep, then look for a ticket
                if s.write_ticket { break; }
            }
            s.waiting_writers -= 1;
            s.write_ticket = false; // I was invited
        }
        s.writing = true;
    }

    fn end_write(&self) {
        let mut s = self.state.lock().unwrap();
        s.writing = false;
        if s.waiting_readers > 0 {
            s.read_tickets = s.waiting_readers; // the writer invites all waiting readers
            self.cond_read.notify_all();
        } else if s.waiting_writers > 0 {
            s.write_ticket = true; // or one writer
            self.cond_write.notify_one();
        }
    }
}

impl<T: Send + Sync> Rw<T> for Handoff<T> {
    fn new(data: T) -> Self {
        Handoff {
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
