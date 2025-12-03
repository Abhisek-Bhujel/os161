#include <types.h>
#include <kern/errno.h>
#include <lib.h>
#include <machine/pcb.h>
#include <machine/spl.h>
#include <machine/trapframe.h>
#include <kern/callno.h>
#include <syscall.h>

/* forward-declare; see below */
static int dumb_sys_write(int unused_fd, userptr_t str, size_t bytes, int32_t *retval);

/*
 * System call handler.
 *
 * A pointer to the trapframe created during exception entry (in
 * exception.S) is passed in.
 *
 * The calling conventions for syscalls are as follows: Like ordinary
 * function calls, the first 4 32-bit arguments are passed in the 4
 * argument registers a0-a3. In addition, the system call number is
 * passed in the v0 register.
 *
 * On successful return, the return value is passed back in the v0
 * register, like an ordinary function call, and the a3 register is
 * also set to 0 to indicate success.
 *
 * On an error return, the error code is passed back in the v0
 * register, and the a3 register is set to 1 to indicate failure.
 * (Userlevel code takes care of storing the error code in errno and
 * returning the value -1 from the actual userlevel syscall function.
 * See src/lib/libc/syscalls.S and related files.)
 *
 * Upon syscall return the program counter stored in the trapframe
 * must be incremented by one instruction; otherwise the exception
 * return code will restart the "syscall" instruction and the system
 * call will repeat forever.
 *
 * Since none of the OS/161 system calls have more than 4 arguments,
 * there should be no need to fetch additional arguments from the
 * user-level stack.
 *
 * Watch out: if you make system calls that have 64-bit quantities as
 * arguments, they will get passed in pairs of registers, and not
 * necessarily in the way you expect. We recommend you don't do it.
 * (In fact, we recommend you don't use 64-bit quantities at all. See
 * arch/mips/include/types.h.)
 */

void
mips_syscall(struct trapframe *tf)
{
	assert(curspl==0);

	int callno = tf->tf_v0;

	/*
	 * Initialize retval to 0. Many of the system calls don't really return a
	 * value, just 0 for success and -1 on error. Since retval is the value
	 * returned on success, initialize it to 0 by default; thus it's not
	 * necessary to deal with it except for calls that return other values, 
	 * like write.
	 * 
	 * Initialize err to 0 because some syscalls don't set err, and it can be
	 * hard to notice that you need to set it. But BE AWARE of the if(err) 
	 * logic after the switch statement! This is very important to understand
	 * when you're working on syscalls.
	 */

	int32_t retval = 0;
	int err = 0;

	switch (callno) {
	    case SYS_reboot:
		err = sys_reboot(tf->tf_a0);
		break;

	    /* Add stuff here */
 

 
		/*
		 * A (rather poor) implementation of SYS_write is provided already.
		 * In a real operating system, SYS_write would take as an argument
		 * a file descriptor, and write the data to that file descriptor,
		 * but our syscalls assignment does not go in to that much detail.
		 * 
		 * Instead, SYS_write simply writes out to the kernel console. This
		 * is enough for userspace programs to call printf() and get visible
		 * output.
		 */
		case SYS_write:
		err = dumb_sys_write((int)tf->tf_a0, (userptr_t)(tf->tf_a1), (size_t)tf->tf_a2, &retval);
		break;

		/*
		 * Also provide a dummy implementation of sleep() for test program usage.
		 *
		 * Note that the reason this isn't a perfect implementation is twofold:
		 * 1. clocksleep does not actually sleep for an exact number of seconds:
		 *    it could be that the next 'lbolt' tick is as soon as we call it.
		 * 2. We don't have signals implemented, so the functionality of sleep
		 *    where it should be interrupted simply does not exist.
		 */
		case SYS_sleep:
		clocksleep(tf->tf_a0);
		err = 0;
		retval = 0; /* We weren't interrupted */
		break;

	    default:
		kprintf("Unknown syscall %d\n", callno);
		err = ENOSYS;
		break;
	}


	if (err) {
		/*
		 * Return the error code. This gets converted at
		 * userlevel to a return value of -1 and the error
		 * code in errno.
		 */
		tf->tf_v0 = err;
		tf->tf_a3 = 1;      /* signal an error */
	}
	else {
		/* Success. */
		tf->tf_v0 = retval;
		tf->tf_a3 = 0;      /* signal no error */
	}
	
	/*
	 * Now, advance the program counter, to avoid restarting
	 * the syscall over and over again.
	 */
	
	tf->tf_epc += 4;

	/* Make sure the syscall code didn't forget to lower spl */
	assert(curspl==0);
}

void
md_forkentry(struct trapframe *tf)
{
	/*
	 * This function is provided as a reminder. You need to write
	 * both it and the code that calls it.
	 *
	 * Thus, you can trash it and do things another way if you prefer.
	 */

	(void)tf;
}

/**
 * dumb_sys_write: implements enough of a write() syscall to accomplish two
 * things:
 * 1. Get output on the kernel console
 * 2. Write in somewhat non-interleaved chunks that could be automatically
 * graded
 * 
 * dumb_sys_write therefore ignores the file descriptor, and simply dumps all
 * data it receives straight to the kernel console. However, it does so in
 * 128-byte chunks, which means with proper usage of dumb_sys_write from
 * userspace, it is possible to prevent some interleaving of output. This is
 * very convenient for writing test programs.
 */
static int
dumb_sys_write(int unused_fd, userptr_t str, size_t bytes, int32_t *retval) {
	(void)unused_fd; /* The dumb sys_write does not use the fd. */
	
	char buf[128];
	size_t written = 0;

	uintptr_t ptr = (uintptr_t)str;
	int err = 0;

	while(written < bytes) {
		/* Copy up to 127 bytes at a time from userspace */
		size_t next_copy_size = bytes - written;
		if(next_copy_size > 127) next_copy_size = 127;

		/* Copy part of the string from userspace */
		err = copyin((userptr_t)ptr, buf, next_copy_size);
		if(err != 0) {
			/* If copyin failed, we should return that error. */
			return err;
		}

		/* Null-terminate it */
		buf[next_copy_size] = 0;

		/* Print it out */
		kprintf("%s", buf);

		/* We've written that many more bytes */
		written += next_copy_size;

		/* We need to start from later in the string next loop iteration. */
		ptr += next_copy_size;
	}

	/* Return the number of bytes written */
	if(retval) *retval = (int32_t)written;

	return err;
}