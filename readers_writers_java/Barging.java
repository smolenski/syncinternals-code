public class Barging {
    static void work(long ms) { // simulates work
        try {
            Thread.sleep(ms);
        } catch (InterruptedException e) {
            throw new RuntimeException(e);
        }
    }

    // one greedy thread comes back at once, for 2 seconds; how long does one guest of the other kind wait?
    static long guestWaits(Runnable greedyIn, Runnable greedyOut, Runnable guestIn, Runnable guestOut)
            throws InterruptedException {
        long start = System.nanoTime();
        Thread greedy = new Thread(() -> {
            while (System.nanoTime() - start < 2_000_000_000L) {
                greedyIn.run();
                work(50);
                greedyOut.run(); // no break
            }
        });
        greedy.start();
        work(20);
        long came = System.nanoTime();
        guestIn.run();
        long waited = (System.nanoTime() - came) / 1_000_000;
        guestOut.run();
        greedy.join();
        return waited;
    }

    public static void main(String[] args) throws InterruptedException {
        RW lock = RW.create(args[0]);
        System.out.println("reader waits, greedy writer:  "
            + guestWaits(lock::startWrite, lock::endWrite, lock::startRead, lock::endRead) + " ms");
        System.out.println("writer waits, greedy reader:  "
            + guestWaits(lock::startRead, lock::endRead, lock::startWrite, lock::endWrite) + " ms");
    }
}
