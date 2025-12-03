/*
 * Synchronization primitives.
 * See synch.h for specifications of the functions.
 */

#include <types.h>
#include <lib.h>
#include <synch.h>
#include <thread.h>
#include <curthread.h>
#include <machine/spl.h>

////////////////////////////////////////////////////////////
//
// Semaphore.

struct sem_t *
sem_create(const char *namearg, int initial_count)
{
	struct sem_t *sem;

	assert(initial_count >= 0);

	sem = kmalloc(sizeof(struct sem_t));
	if (sem == NULL) {
		return NULL;
	}

	sem->name = kstrdup(namearg);
	if (sem->name == NULL) {
		kfree(sem);
		return NULL;
	}

	sem->count = initial_count;
	return sem;
}

void
sem_destroy(struct sem_t *sem)
{
	int spl;
	assert(sem != NULL);

	spl = splhigh();
	assert(thread_hassleepers(sem)==0);
	splx(spl);

	/*
	 * Note: while someone could theoretically start sleeping on
	 * the semaphore after the above test but before we free it,
	 * if they're going to do that, they can just as easily wait
	 * a bit and start sleeping on the semaphore after it's been
	 * freed. Consequently, there's not a whole lot of point in 
	 * including the kfrees in the splhigh block, so we don't.
	 */

	kfree(sem->name);
	kfree(sem);
}

void 
sem_wait(struct sem_t *sem)
{
	int spl;
	assert(sem != NULL);

	/*
	 * May not block in an interrupt handler.
	 *
	 * For robustness, always check, even if we can actually
	 * complete the sem_wait without blocking.
	 */
	assert(in_interrupt==0);

	spl = splhigh();
	while (sem->count==0) {
		thread_sleep(sem);
	}
	assert(sem->count>0);
	sem->count--;
	splx(spl);
}

void
sem_post(struct sem_t *sem)
{
	int spl;
	assert(sem != NULL);
	spl = splhigh();
	sem->count++;
	assert(sem->count>0);
	thread_wake_one(sem);
	splx(spl);
}

////////////////////////////////////////////////////////////
//
// Mutex Lock Implementation (struct mutex_t type)

struct mutex_t *
mutex_create(const char *name)
{
	struct mutex_t *lock;

	lock = kmalloc(sizeof(struct mutex_t));
	if (lock == NULL) {
		return NULL;
	}

	lock->name = kstrdup(name);
	if (lock->name == NULL) {
		kfree(lock);
		return NULL;
	}
	
	// add stuff here as needed
	
	return lock;
}

void
mutex_destroy(struct mutex_t *lock)
{
	assert(lock != NULL);

	// add stuff here as needed

	kfree(lock->name);
	kfree(lock);
}

void
mutex_lock(struct mutex_t *lock)
{
  // Write This
  
  (void)lock;  // suppress warning until code gets written
}

void
mutex_unlock(struct mutex_t *lock)
{
  // Write This
  
  (void)lock;  // suppress warning until code gets written
}

int
mutex_do_i_hold(struct mutex_t *lock)
{
  // Write This
  
  (void)lock;  // suppress warning until code gets written

	return 1;
}

////////////////////////////////////////////////////////////
//
// Condition Variable Implementation (struct cv_t type)


struct cv_t *
cv_create(const char *name)
{
	struct cv_t *cv;

	cv = kmalloc(sizeof(struct cv_t));
	if (cv == NULL) {
		return NULL;
	}

	cv->name = kstrdup(name);
	if (cv->name==NULL) {
		kfree(cv);
		return NULL;
	}
	
	// add stuff here as needed
	
	return cv;
}

void
cv_destroy(struct cv_t *cv)
{
	assert(cv != NULL);

	// add stuff here as needed
	
	kfree(cv->name);
	kfree(cv);
}

void
cv_wait(struct cv_t *cv, struct mutex_t *lock)
{
  // Write this
  (void)cv;    // suppress warning until code gets written;
  (void)lock;  // suppress warning until code gets written;
}

void
cv_signal(struct cv_t *cv)
{
  // Write this
  (void)cv;    // suppress warning until code gets written;
}

void
cv_broadcast(struct cv_t *cv)
{
  // Write this
  (void)cv;    // suppress warning until code gets written;
}
