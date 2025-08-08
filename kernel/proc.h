struct proc
{
  struct spinlock lock;

  // p->lock must be held when using these:
  enum procstate state; // Process state
  void *chan;           // If non-zero, sleeping on chan
  int killed;           // If non-zero, have been killed
  int xstate;           // Exit status to be returned to parent's wait
  int pid;              // Process ID

  // wait_lock must be held when using this:
  struct proc *parent; // Parent process

  // these are private to the process, so p->lock need not be held.
  uint64_t kstack;               // Virtual address of kernel stack
  uint64_t sz;                   // Size of process memory (bytes)
  pagetable_t pagetable;       // User page table
  struct trapframe *trapframe; // data page for trampoline.S
  struct context context;      // swtch() here to run process
  struct file *ofile[NOFILE];  // Open files
  struct inode *cwd;           // Current directory
  char name[16];               // Process name (debugging)

  int mask; // for checking on which processes we have to report

  // FOR FCFS
  int starttime; // when process was created

  // FOR LBS
  int tickets;

  // FOR PBS
  int runtime;    // how long the process ran for in 1 cycle
  int sleeptime;  // how long the process was sleeping fot in 1 cycle
  int niceness;   // [0,10] : to calculate dynamic priority
  int stpriority; // static priority ( default - 60)
  int numpicked;  // number of times process was picked by scheduler

  // FOR MLFQ
  int queueno;   // queueno
  int inqueue;   // whether or not a part of queue
  int timeslice; // timeslice in this queue
  int qitime;    // Entry time in this queue
  int qrtime[5]; // run time in 5 queues

  // FOR SIGALARM
  int is_sigalarm;     // 0 or 1 if sigalarm
  int alarmint;        // interval of ticks
  uint64_t alarmhandler; // handler function for sigalarm
  int tslalarm;        // time passed since last alarm call was done
  struct trapframe *tf_copy; // copy of trapframe for signal handling
  int readid;
  
  // FOR WAITX
  int etime; // when the process exited
};

struct trapframe
{
  uint64_t kernel_satp;   // kernel page table
  uint64_t kernel_sp;     // top of process's kernel stack
  uint64_t kernel_trap;   // usertrap()
  uint64_t epc;           // saved user program counter
  uint64_t kernel_hartid; // saved kernel tp
  uint64_t ra;            // return address
  uint64_t sp;            // stack pointer
  uint64_t gp;            // global pointer
  uint64_t tp;            // thread pointer
  uint64_t t0;            // temporary register
  uint64_t t1;            // temporary register
  uint64_t t2;            // temporary register
  uint64_t s0;            // saved register
  uint64_t s1;            // saved register
  uint64_t a0;            // argument registers
  uint64_t a1;
  uint64_t a2;
  uint64_t a3;
  uint64_t a4;
  uint64_t a5;
  uint64_t a6;
  uint64_t a7;
  uint64_t s2;            // saved register
  uint64_t s3;            // saved register
  uint64_t s4;            // saved register
  uint64_t s5;            // saved register
  uint64_t s6;            // saved register
  uint64_t s7;            // saved register
  uint64_t s8;            // saved register
  uint64_t s9;            // saved register
  uint64_t s10;           // saved register
  uint64_t s11;           // saved register
  uint64_t t3;            // temporary register
  uint64_t t4;            // temporary register
  uint64_t t5;            // temporary register
  uint64_t t6;            // temporary register
};

int sys_sigalarm(void)
{
  int alarm_interval;
  uint64_t handler;

  // Fetch arguments: alarm interval and handler address
  if (argint(0, &alarm_interval) < 0 || argaddr(1, &handler) < 0)
    return -1;

  // Get the current process
  struct proc *p = myproc();

  // Set the alarm values
  p->alarmint = alarm_interval;
  p->alarmhandler = handler;
  p->is_sigalarm = 1;
  p->tslalarm = 0; // Reset the alarm time

  return 0;
}
int sys_sigreturn(void)
{
  struct trapframe *tf;
  struct proc *p = myproc();

  // Fetch the trapframe to restore the state
  tf = p->trapframe;

  // Restore the registers and context from the trapframe
  // Set the program counter to return to the point of the system call
  tf->epc = tf->ra;
  
  // Restore callee-saved registers (s0-s11, etc.)
  p->context.ra = tf->ra;
  p->context.sp = tf->sp;

  // Update process state (e.g., resume from where it was interrupted)
  p->state = RUNNABLE;

  // Return from the signal handler, allowing process execution to resume
  return 0;
}
