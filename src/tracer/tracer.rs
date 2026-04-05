use std::usize;

use nix::{
    libc::{PTRACE_ATTACH, PTRACE_GETREGS, PTRACE_SETOPTIONS, PTRACE_SYSCALL },
    unistd::Pid,
};
use crate::tracer::{sig_handler::{SigHandler, Error}, user_regs::Regs};


pub struct Tracer {
    handler: SigHandler
}

impl Tracer {
    pub fn new(pid: i32) -> Self {
        let pid_wrapper = Pid::from_raw(pid);

        Tracer { handler: SigHandler::new(pid) }
    }

    pub async fn start(&self) -> Result<(), Error> {
        self.attach_to_process()?;
        self.intercept_syscall()?;

        Ok(())
    }

    fn attach_to_process(&self) -> Result<(), Error> {
        self.handler.ptrace(PTRACE_ATTACH, 0, 0)?;
        self.handler.waitpid()?;
        //self.ptrace(PTRACE_SETOPTIONS, 0, PTRACE_O)

        Ok(())
    }

    fn intercept_syscall(&self) -> Result<(), Error> {
        self.handler.ptrace(PTRACE_SYSCALL, 0, 0)?;
        loop {
            self.handler.waitpid()?;

            let regs = Regs::default();
            self.handler.ptrace(PTRACE_GETREGS, 0, std::ptr::from_ref(&regs).addr())?;

            self.handler.handle_sig(regs);

            self.handler.ptrace(PTRACE_SYSCALL, 0, 0)?;
        }

        Ok(())
    }

  
}
