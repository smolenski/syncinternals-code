#pragma once
#include <pthread.h>

class Mutex {                                   // Linux with glibc only
public:
  void lock()          { pthread_rwlock_wrlock(&rw); }
  void unlock()        { pthread_rwlock_unlock(&rw); }
  void lock_shared()   { pthread_rwlock_rdlock(&rw); }
  void unlock_shared() { pthread_rwlock_unlock(&rw); }

private:
  pthread_rwlock_t rw = PTHREAD_RWLOCK_WRITER_NONRECURSIVE_INITIALIZER_NP;
};
