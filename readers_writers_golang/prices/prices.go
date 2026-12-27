package main

import (
	"fmt"
	"sync"
)

type Prices struct {
	mu     sync.RWMutex // protects prices
	prices map[string]int
}

func (p *Prices) Get(name string) int {
	p.mu.RLock() // reader: together with other readers
	defer p.mu.RUnlock()
	return p.prices[name]
}

func (p *Prices) Set(name string, price int) {
	p.mu.Lock() // writer: alone
	defer p.mu.Unlock()
	p.prices[name] = price
}

func main() {
	p := &Prices{prices: map[string]int{}}
	p.Set("tea", 3)
	var wg sync.WaitGroup
	wg.Go(func() { p.Set("coffee", 5) })
	wg.Go(func() { p.Get("tea") })
	wg.Go(func() { p.Get("tea") })
	wg.Wait()
	fmt.Printf("tea %d, coffee %d\n", p.Get("tea"), p.Get("coffee"))
}
