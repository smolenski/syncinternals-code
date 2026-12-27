import java.util.concurrent.locks.*;

class Handoff implements RW {
    private final Lock m = new ReentrantLock();
    private final Condition condRead = m.newCondition(); // readers sleep here
    private final Condition condWrite = m.newCondition(); // writers sleep here
    private int readers, waitingReaders, waitingWriters;
    private int readTickets; // invited readers, not inside yet
    private boolean writeTicket; // an invited writer, not inside yet
    private boolean writing;

    public void startRead() {
        m.lock();
        try {
            if (writing || writeTicket || (waitingWriters > 0 && readTickets == 0)) {
                ++waitingReaders;
                while (readTickets == 0) condRead.awaitUninterruptibly();
                --waitingReaders;
                --readTickets; // I was invited
            }
            ++readers;
        } finally {
            m.unlock();
        }
    }

    public void endRead() {
        m.lock();
        try {
            --readers;
            if (readers + readTickets == 0 && waitingWriters > 0) {
                writeTicket = true; // the last reader invites one writer
                condWrite.signal();
            }
        } finally {
            m.unlock();
        }
    }

    public void startWrite() {
        m.lock();
        try {
            if (writing || writeTicket || readers + readTickets > 0) {
                ++waitingWriters;
                do condWrite.awaitUninterruptibly(); while (!writeTicket);
                --waitingWriters;
                writeTicket = false; // I was invited
            }
            writing = true;
        } finally {
            m.unlock();
        }
    }

    public void endWrite() {
        m.lock();
        try {
            writing = false;
            if (waitingReaders > 0) {
                readTickets = waitingReaders; // the writer invites all waiting readers
                condRead.signalAll();
            } else if (waitingWriters > 0) {
                writeTicket = true; // or one writer
                condWrite.signal();
            }
        } finally {
            m.unlock();
        }
    }
}
