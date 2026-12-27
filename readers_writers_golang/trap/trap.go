package main

import (
	"fmt"
	"sync"
	"time"
)

func main() {
	var mu sync.RWMutex

	go func() {
		time.Sleep(100 * time.Millisecond) // come between the two reads
		mu.Lock()                          // waits for the first read to end
		mu.Unlock()
	}()

	mu.RLock()
	fmt.Println("first read lock")
	time.Sleep(200 * time.Millisecond) // give the writer time to come
	mu.RLock()                         // WRONG: waits for the writer
	fmt.Println("second read lock")
	mu.RUnlock()
	mu.RUnlock()
}
