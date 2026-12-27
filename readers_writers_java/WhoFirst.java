import java.util.*;
import java.util.concurrent.atomic.*;

public class WhoFirst {
    static void work(long ms) { // simulates work
        try {
            Thread.sleep(ms);
        } catch (InterruptedException e) {
            throw new RuntimeException(e);
        }
    }

    static long now() { return System.nanoTime() / 1_000_000; }

    static Thread start(Runnable r) {
        Thread t = new Thread(r);
        t.start();
        return t;
    }

    static void joinAll(List<Thread> threads) throws InterruptedException {
        for (Thread t : threads) t.join();
    }

    static long onlyReaders(RW lock) throws InterruptedException { // 5 readers come together
        List<Thread> readers = new ArrayList<>();
        long start = now();
        for (int i = 0; i < 5; ++i)
            readers.add(start(() -> { lock.startRead(); work(100); lock.endRead(); }));
        joinAll(readers);
        return now() - start;
    }

    // 3 threads come again and again, for 2 seconds; how long does one guest of the other kind wait?
    static long guestWaits(Runnable crowdIn, Runnable crowdOut, Runnable guestIn, Runnable guestOut)
            throws InterruptedException {
        List<Thread> crowd = new ArrayList<>();
        long start = now();
        for (int i = 0; i < 3; ++i) {
            int first = 20 * i; // so they do not come at the same time
            crowd.add(start(() -> {
                work(first);
                while (now() - start < 2000) {
                    crowdIn.run();
                    work(50);
                    crowdOut.run();
                    work(10);
                }
            }));
        }
        work(120);
        long came = now();
        guestIn.run();
        long waited = now() - came;
        guestOut.run();
        joinAll(crowd);
        return waited;
    }

    // a writer is inside; outside: reader, writer, reader, writer... How many readers go in together?
    static int together(RW lock) throws InterruptedException {
        AtomicInteger inside = new AtomicInteger(), most = new AtomicInteger();
        List<Thread> threads = new ArrayList<>();
        lock.startWrite();
        for (int i = 0; i < 5; ++i) {
            threads.add(start(() -> {
                lock.startRead();
                most.accumulateAndGet(inside.incrementAndGet(), Math::max);
                work(50);
                inside.decrementAndGet();
                lock.endRead();
            }));
            work(10); // so they come in this order
            threads.add(start(() -> { lock.startWrite(); work(50); lock.endWrite(); }));
            work(10);
        }
        lock.endWrite();
        joinAll(threads);
        return most.get();
    }

    public static void main(String[] args) throws InterruptedException {
        RW lock = RW.create(args[0]);
        System.out.println("5 readers, 100 ms each:       " + onlyReaders(lock) + " ms");
        System.out.println("writer waits, busy readers:   "
            + guestWaits(lock::startRead, lock::endRead, lock::startWrite, lock::endWrite) + " ms");
        System.out.println("reader waits, busy writers:   "
            + guestWaits(lock::startWrite, lock::endWrite, lock::startRead, lock::endRead) + " ms");
        System.out.println("waiting readers together:     " + together(lock) + " of 5");
    }
}
