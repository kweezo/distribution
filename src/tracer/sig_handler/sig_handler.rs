
use nix::libc::{ENOSYS, PTRACE_PEEKDATA, PTRACE_PEEKUSER};

use crate::tracer::{Tracer, sig_handler::clone_args::CloneArgs, user_regs::Regs};

use std::{clone, usize};

use nix::{
    libc::{PTRACE_ATTACH, PTRACE_GETREGS, PTRACE_SETOPTIONS, PTRACE_SYSCALL },
    sys::wait::{WaitPidFlag, waitpid},
    unistd::Pid,
};
use syscalls::{SyscallArgs, Sysno, syscall};

const PTRACE_SYSCALL_NUM: Sysno = Sysno::new(101).unwrap();

#[derive(Debug)]
pub enum Error {
    SYSCALL(i32),
    WAITPID(i32),
}

pub struct SigHandler {
    pid: Pid,
}

impl SigHandler {
    pub fn new(pid: i32) -> SigHandler {
        let pid_wrapper = Pid::from_raw(pid);
        SigHandler { pid: pid_wrapper }
    }

    pub fn handle_sig(&self, regs: Regs) {
        //56, 57, 58, 435
        match regs.orig_rax { 
            435 =>  self.handle_clone3(regs),// clone, fork, vfork, clone3
            _ => ()
        }
    }

    fn handle_clone3(&self, regs: Regs) {
        if regs.rax != -ENOSYS as usize{
            dbg!("fork exit");
            ()
        }
        dbg!(regs.rsi);
        let clone_args: CloneArgs = self.read_struct_from_mem(regs.rsi).unwrap();
        dbg!(clone_args);
    }

    fn read_struct_from_mem<T: Copy>(&self, ptr: usize)  -> Result<T, Error> where [(); std::mem::size_of::<T>()/8]: {
        //const MEM_ARR_SIZE: usize = std::mem::size_of::<T>()/2;
        let mut mem_arr: [u64; std::mem::size_of::<T>()/8] = [0; std::mem::size_of::<T>()/8];
        dbg!(ptr);

        for i in 0..std::mem::size_of::<T>()/8 {
            dbg!(i);
            mem_arr[i] = self.ptrace(PTRACE_PEEKDATA, ptr + i * 8, 0)? as u64;
        }

        Ok(unsafe { *(mem_arr.as_ptr() as *const T) })
    }


    pub fn ptrace(&self, op: u32, addr: usize, data: usize) -> Result<usize, Error> {
        let args = SyscallArgs::new(op as usize, self.pid.as_raw() as usize, addr, data, 0, 0);

        unsafe {
            match syscall(PTRACE_SYSCALL_NUM, &args) {
                Err(e) => Err(Error::SYSCALL(e.into_raw())),
                Ok(ret) => Ok(ret)
            }
        }
    }

    pub fn waitpid(&self) -> Result<(), Error> {
        if let Err(e) = waitpid(Pid::from_raw(-1), Some(WaitPidFlag::WUNTRACED)) {
            return Err(Error::WAITPID(e as i32));
        }

        Ok(())
    }
}