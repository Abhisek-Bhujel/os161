/*
 * Header file for synchronization primitives.
 */

#ifndef _SYNCH_H_
#define _SYNCH_H_

/*
 * Dijkstra-style semaphore.
 * Operations:
 *     sem_wait (P - proberen): decrement count. If the count is 0, block until
 *                   the count is 1 again before decrementing.
 *     sem_post (V - verhogen): increment count.
 * 
 * Both operations are atomic.
 *
 * The name field is for easier debugging. A copy of the name is made
 * internally.
 */

struct sem_t {
	char *name;
	volatile int count;
};

struct sem_t *sem_create(const char *name, int initial_count);
void              sem_wait(struct sem_t *);
void              sem_post(struct sem_t *);
void              sem_destroy(struct sem_t *);


/*
 * Simple lock for mutual exclusion.
 * Operations:
 *    mutex_lock - Get the lock. Only one thread can hold the lock at the
 *                   same time.
 *    mutex_unlock - Free the lock. Only the thread holding the lock may do
 *                   this.
 *    mutex_do_i_hold - Return true if the current thread holds the lock; 
 *                   false otherwise.
 *
 * These operations must be atomic. You get to write them.
 *
 * When the lock is created, no thread should be holding it. Likewise,
 * when the lock is destroyed, no thread should be holding it.
 *
 * The name field is for easier debugging. A copy of the name is made
 * internally.
 */

struct mutex_t {
	char *name;
	// add what you need here
	// (don't forget to mark things volatile as needed)
};


struct mutex_t *mutex_create(const char *name);
void            mutex_lock(struct mutex_t *);
void            mutex_unlock(struct mutex_t *);
int             mutex_do_i_hold(struct mutex_t *);
void            mutex_destroy(struct mutex_t *);


/*
 * Condition variable.
 *
 * Note that the "variable" is a bit of a misnomer: a CV is normally used
 * to wait until a variable meets a particular condition, but there's no
 * actual variable, as such, in the CV.
 *
 * Operations:
 *    cv_wait      - Release the supplied lock, go to sleep, and, after
 *                   waking up again, re-acquire the lock.
 *    cv_signal    - Wake up one thread that's sleeping on this CV.
 *    cv_broadcast - Wake up all threads sleeping on this CV.
 *
 * For cv_wait, the current thread must hold the lock passed 
 * in. Note that under normal circumstances the same lock should be used
 * on all operations with any particular CV.
 *
 * These operations must be atomic. You get to write them.
 *
 * These CVs are expected to support Mesa semantics, that is, no
 * guarantees are made about scheduling.
 *
 * The name field is for easier debugging. A copy of the name is made
 * internally.
 */

struct cv_t {
	char *name;
	// add what you need here
	// (don't forget to mark things volatile as needed)
};

struct cv_t *cv_create(const char *name);
void       cv_wait(struct cv_t *cv, struct mutex_t *lock);
void       cv_signal(struct cv_t *cv);
void       cv_broadcast(struct cv_t *cv);
void       cv_destroy(struct cv_t *);

#endif /* _SYNCH_H_ */
