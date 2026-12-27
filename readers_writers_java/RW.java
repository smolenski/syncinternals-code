import java.util.concurrent.locks.*;

interface RW { // what every lock in our test can do
    void startRead();
    void endRead();
    void startWrite();
    void endWrite();

    static RW of(ReadWriteLock lock) { // use a lock from the standard library
        return new RW() {
            public void startRead() { lock.readLock().lock(); }
            public void endRead() { lock.readLock().unlock(); }
            public void startWrite() { lock.writeLock().lock(); }
            public void endWrite() { lock.writeLock().unlock(); }
        };
    }

    static RW create(String name) {
        return switch (name) {
            case "default" -> of(new ReentrantReadWriteLock());
            case "fair" -> of(new ReentrantReadWriteLock(true));
            case "tickets" -> new Tickets();
            case "handoff" -> new Handoff();
            default -> throw new IllegalArgumentException(name);
        };
    }
}
