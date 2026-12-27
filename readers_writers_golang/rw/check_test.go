package main

import (
	"sync"
	"sync/atomic"
	"testing"
)

func check(t *testing.T, name string, l RWLock) {
	const N = 20000 // operations per goroutine
	a, b := 0, 0    // writers keep them equal
	var bad atomic.Int64
	var wg sync.WaitGroup
	for range 4 {
		wg.Go(func() {
			for range N {
				l.Lock()
				a++
				b++
				l.Unlock()
			}
		})
		wg.Go(func() {
			for range N {
				l.RLock()
				if a != b {
					bad.Add(1)
				}
				l.RUnlock()
			}
		})
	}
	wg.Wait()
	t.Logf("%s: writes: %d of %d, bad reads: %d", name, a, 4*N, bad.Load())
	if a != 4*N || bad.Load() != 0 {
		t.Fail()
	}
}

func TestCheck(t *testing.T) {
	check(t, "readers first", NewReadersFirst())
	check(t, "sync.RWMutex", &sync.RWMutex{})
	check(t, "tickets", NewTickets())
	check(t, "handoff", NewHandoff())
}
