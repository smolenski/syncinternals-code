import java.util.*;
import java.util.concurrent.locks.*;

public class Prices {
    private final ReadWriteLock lock = new ReentrantReadWriteLock();
    private final Map<String, Integer> prices = new HashMap<>();

    int get(String name) {
        lock.readLock().lock(); // reader: together with other readers
        try {
            return prices.getOrDefault(name, 0);
        } finally {
            lock.readLock().unlock();
        }
    }

    void set(String name, int price) {
        lock.writeLock().lock(); // writer: alone
        try {
            prices.put(name, price);
        } finally {
            lock.writeLock().unlock();
        }
    }

    public static void main(String[] args) throws InterruptedException {
        Prices p = new Prices();
        p.set("tea", 3);
        List<Thread> threads = List.of(
            new Thread(() -> p.set("coffee", 5)),
            new Thread(() -> p.get("tea")),
            new Thread(() -> p.get("tea")));
        for (Thread t : threads) t.start();
        for (Thread t : threads) t.join();
        System.out.println("tea " + p.get("tea") + ", coffee " + p.get("coffee"));
    }
}
