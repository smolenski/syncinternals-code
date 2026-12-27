import java.util.*;
import java.util.concurrent.atomic.*;

public class Check {
    static long a = 0, b = 0; // writers keep them equal

    public static void main(String[] args) throws InterruptedException {
        final int N = 20000; // operations per thread
        RW lock = RW.create(args[0]);
        AtomicLong bad = new AtomicLong();
        List<Thread> threads = new ArrayList<>();
        for (int t = 0; t < 4; ++t) {
            threads.add(new Thread(() -> {
                for (int i = 0; i < N; ++i) { lock.startWrite(); ++a; ++b; lock.endWrite(); }
            }));
            threads.add(new Thread(() -> {
                for (int i = 0; i < N; ++i) { lock.startRead(); if (a != b) bad.incrementAndGet(); lock.endRead(); }
            }));
        }
        for (Thread t : threads) t.start();
        for (Thread t : threads) t.join();
        System.out.println("writes: " + a + " of " + 4 * N + ", bad reads: " + bad);
    }
}
