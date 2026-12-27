import java.util.concurrent.locks.*;

class Tickets implements RW {
    private final Lock m = new ReentrantLock();
    private final Condition condRead = m.newCondition(); // readers sleep here
    private final Condition condWrite = m.newCondition(); // writers sleep here
    private int readers, waitingReaders, waitingWriters;
    private int tickets; // invited readers, not inside yet
    private boolean writing;

    private boolean mayRead() { // the rule for a reader without a ticket
        return !writing && (readers + tickets == 0 || waitingWriters == 0);
    }

    public void startRead() {
        m.lock();
        try {
            ++waitingReaders;
            while (tickets == 0 && !mayRead()) condRead.awaitUninterruptibly();
            --waitingReaders;
            ++readers;
            if (tickets > 0) {
                --tickets; // I was invited
            } else if (waitingReaders > 0) {
                tickets = waitingReaders; // I am the first: invite the others
                condRead.signalAll();
            }
        } finally {
            m.unlock();
        }
    }

    public void endRead() {
        m.lock();
        try {
            --readers;
            if (readers + tickets == 0) condWrite.signal();
        } finally {
            m.unlock();
        }
    }

    public void startWrite() {
        m.lock();
        try {
            ++waitingWriters;
            while (writing || readers + tickets > 0) condWrite.awaitUninterruptibly();
            --waitingWriters;
            writing = true;
        } finally {
            m.unlock();
        }
    }

    public void endWrite() {
        m.lock();
        try {
            writing = false;
            if (waitingReaders > 0) condRead.signal();
            else condWrite.signal();
        } finally {
            m.unlock();
        }
    }
}
