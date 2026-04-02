use std::usize;

use nix::{libc::{PTRACE_SYSCALL, ptrace}, sys::wait::{self, waitpid}, unistd::Pid};
use syscalls::{SyscallArgs, Sysno, syscall};

use super::user_regs;

enum Error {
    SYSCALL
}

struct Tracer {
    pid: Pid,
}

const PTRACE_SYSCALL_NUM: Sysno = Sysno::new(PTRACE_SYSCALL as usize).unwrap();

impl Tracer {
    pub fn new(pid: i32) -> Self {
        let pid_wrapper = Pid::from_raw(pid);
        
        Tracer { pid: pid_wrapper }
    }

    async fn start() {

    }

    fn ptrace(&self, op: usize, addr: usize, data: usize) -> Result<(), Error> {
        let args = SyscallArgs::new(
            op, self.pid.as_raw() as usize, addr, data, 0, 0
        );

        unsafe {
            let res = syscall(PTRACE_SYSCALL_NUM, &args);

            if let Err(e) = res {
                eprintln!("ptrace op {}, address {} and data {} failed\nERR: {}",
                 op, addr, data, e.description().unwrap());
                return Err(Error::SYSCALL);
            }
        }

        return Ok(());
    }
}