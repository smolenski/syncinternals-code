package main

import "sync"

type Handoff struct {
	m         sync.Mutex
	condRead  *sync.Cond // readers sleep here
	condWrite *sync.Cond // writers sleep here

	readers, waitingReaders, waitingWriters int

	readTickets int  // invited readers, not inside yet
	writeTicket bool // an invited writer, not inside yet
	writing     bool
}

func NewHandoff() *Handoff {
	l := &Handoff{}
	l.condRead = sync.NewCond(&l.m)
	l.condWrite = sync.NewCond(&l.m)
	return l
}

func (l *Handoff) RLock() {
	l.m.Lock()
	defer l.m.Unlock()
	if l.writing || l.writeTicket || (l.waitingWriters > 0 && l.readTickets == 0) {
		l.waitingReaders++
		for l.readTickets == 0 {
			l.condRead.Wait()
		}
		l.waitingReaders--
		l.readTickets-- // I was invited
	}
	l.readers++
}

func (l *Handoff) RUnlock() {
	l.m.Lock()
	defer l.m.Unlock()
	l.readers--
	if l.readers+l.readTickets == 0 && l.waitingWriters > 0 {
		l.writeTicket = true // the last reader invites one writer
		l.condWrite.Signal()
	}
}

func (l *Handoff) Lock() {
	l.m.Lock()
	defer l.m.Unlock()
	if l.writing || l.writeTicket || l.readers+l.readTickets > 0 {
		l.waitingWriters++
		l.condWrite.Wait() // first sleep, then look for a ticket
		for !l.writeTicket {
			l.condWrite.Wait()
		}
		l.waitingWriters--
		l.writeTicket = false // I was invited
	}
	l.writing = true
}

func (l *Handoff) Unlock() {
	l.m.Lock()
	defer l.m.Unlock()
	l.writing = false
	if l.waitingReaders > 0 {
		l.readTickets = l.waitingReaders // the writer invites all waiting readers
		l.condRead.Broadcast()
	} else if l.waitingWriters > 0 {
		l.writeTicket = true // or one writer
		l.condWrite.Signal()
	}
}
