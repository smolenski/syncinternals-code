package main

import "sync"

type Tickets struct {
	m         sync.Mutex
	condRead  *sync.Cond // readers sleep here
	condWrite *sync.Cond // writers sleep here

	readers, waitingReaders, waitingWriters int

	tickets int // invited readers, not inside yet
	writing bool
}

func NewTickets() *Tickets {
	l := &Tickets{}
	l.condRead = sync.NewCond(&l.m)
	l.condWrite = sync.NewCond(&l.m)
	return l
}

func (l *Tickets) mayRead() bool { // the rule for a reader without a ticket
	return !l.writing && (l.readers+l.tickets == 0 || l.waitingWriters == 0)
}

func (l *Tickets) RLock() {
	l.m.Lock()
	defer l.m.Unlock()
	l.waitingReaders++
	for l.tickets == 0 && !l.mayRead() {
		l.condRead.Wait()
	}
	l.waitingReaders--
	l.readers++
	if l.tickets > 0 {
		l.tickets-- // I was invited
	} else if l.waitingReaders > 0 {
		l.tickets = l.waitingReaders // I am the first: invite the others
		l.condRead.Broadcast()
	}
}

func (l *Tickets) RUnlock() {
	l.m.Lock()
	defer l.m.Unlock()
	l.readers--
	if l.readers+l.tickets == 0 {
		l.condWrite.Signal()
	}
}

func (l *Tickets) Lock() {
	l.m.Lock()
	defer l.m.Unlock()
	l.waitingWriters++
	for l.writing || l.readers+l.tickets > 0 {
		l.condWrite.Wait()
	}
	l.waitingWriters--
	l.writing = true
}

func (l *Tickets) Unlock() {
	l.m.Lock()
	defer l.m.Unlock()
	l.writing = false
	if l.waitingReaders > 0 {
		l.condRead.Signal()
	} else {
		l.condWrite.Signal()
	}
}
