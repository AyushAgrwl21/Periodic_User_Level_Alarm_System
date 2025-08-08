void usertrap(void)
{
    if (which_dev == 2) {  // Timer interrupt
    struct proc *p = myproc();
    if (p && p->alarm_ticks > 0) {
        p->alarm_elapsed++;
        if (p->alarm_elapsed >= p->alarm_ticks) {
            p->alarm_elapsed = 0;
            memmove(&p->alarm_tf, p->trapframe, sizeof(struct trapframe));
            p->trapframe->epc = p->alarm_handler;
        }
    }
}

}