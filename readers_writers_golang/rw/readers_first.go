package main

import "sync"

type ReadersFirst struct {
	m       sync.Mutex
	cond    *sync.Cond // everybody sleeps here
	readers int
	writing bool
}

func NewReadersFirst() *ReadersFirst {
	l := &ReadersFirst{}
	l.cond = sync.NewCond(&l.m)
	return l
}

func (l *ReadersFirst) RLock() {
	l.m.Lock()
	defer l.m.Unlock()
	for l.writing { // a waiting writer? we don't care
		l.cond.Wait()
	}
	l.readers++
}

func (l *ReadersFirst) RUnlock() {
	l.m.Lock()
	defer l.m.Unlock()
	l.readers--
	l.cond.Broadcast()
}

func (l *ReadersFirst) Lock() {
	l.m.Lock()
	defer l.m.Unlock()
	for l.writing || l.readers > 0 {
		l.cond.Wait()
	}
	l.writing = true
}

func (l *ReadersFirst) Unlock() {
	l.m.Lock()
	defer l.m.Unlock()
	l.writing = false
	l.cond.Broadcast()
}
