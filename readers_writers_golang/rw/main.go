package main

import (
	"fmt"
	"sync"
	"time"
)

type RWLock interface { // sync.RWMutex has these four methods too
	RLock()
	RUnlock()
	Lock()
	Unlock()
}

func work(ms int) { time.Sleep(time.Duration(ms) * time.Millisecond) } // simulates work

func onlyReaders(l RWLock) int64 { // 5 readers come together
	var wg sync.WaitGroup
	start := time.Now()
	for range 5 {
		wg.Go(func() { l.RLock(); work(100); l.RUnlock() })
	}
	wg.Wait()
	return time.Since(start).Milliseconds()
}

// 3 goroutines come again and again, for 2 seconds; how long does one guest of the other kind wait?
func guestWaits(crowdLock, crowdUnlock, guestLock, guestUnlock func()) int64 {
	var wg sync.WaitGroup
	start := time.Now()
	for i := range 3 {
		wg.Go(func() {
			work(20 * i) // so they do not come at the same time
			for time.Since(start) < 2*time.Second {
				crowdLock()
				work(50)
				crowdUnlock()
				work(10)
			}
		})
	}
	work(120)
	came := time.Now()
	guestLock()
	waited := time.Since(came).Milliseconds()
	guestUnlock()
	wg.Wait()
	return waited
}

// one greedy goroutine comes back at once, for 2 seconds; how long does one guest of the other kind wait?
func greedy(greedyLock, greedyUnlock, guestLock, guestUnlock func()) int64 {
	var wg sync.WaitGroup
	start := time.Now()
	wg.Go(func() {
		for time.Since(start) < 2*time.Second {
			greedyLock()
			work(50)
			greedyUnlock() // no break
		}
	})
	work(20)
	came := time.Now()
	guestLock()
	waited := time.Since(came).Milliseconds()
	guestUnlock()
	wg.Wait()
	return waited
}

func test(name string, l RWLock) {
	fmt.Println(name)
	fmt.Println("5 readers, 100 ms each:      ", onlyReaders(l), "ms")
	fmt.Println("writer waits, busy readers:  ", guestWaits(l.RLock, l.RUnlock, l.Lock, l.Unlock), "ms")
	fmt.Println("reader waits, busy writers:  ", guestWaits(l.Lock, l.Unlock, l.RLock, l.RUnlock), "ms")
	fmt.Println("reader waits, greedy writer: ", greedy(l.Lock, l.Unlock, l.RLock, l.RUnlock), "ms")
	fmt.Println("writer waits, greedy reader: ", greedy(l.RLock, l.RUnlock, l.Lock, l.Unlock), "ms")
}

func main() {
	test("readers first", NewReadersFirst())
	test("sync.RWMutex", &sync.RWMutex{})
	test("tickets", NewTickets())
	test("handoff", NewHandoff())
}
