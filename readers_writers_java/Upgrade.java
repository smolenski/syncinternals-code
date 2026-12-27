import java.util.concurrent.TimeUnit;
import java.util.concurrent.locks.*;

public class Upgrade {
    public static void main(String[] args) throws InterruptedException {
        ReadWriteLock lock = new ReentrantReadWriteLock();

        lock.readLock().lock();
        lock.readLock().lock(); // the same thread reads twice: allowed
        System.out.println("read, read: ok");
        // WRONG: a reader wants to become a writer; lock() here would wait forever
        System.out.println("read, write: " + lock.writeLock().tryLock(1, TimeUnit.SECONDS));
        lock.readLock().unlock();
        lock.readLock().unlock();

        lock.writeLock().lock();
        lock.readLock().lock(); // a writer may also read
        System.out.println("write, read: ok");
        lock.readLock().unlock();
        lock.writeLock().unlock();
    }
}
