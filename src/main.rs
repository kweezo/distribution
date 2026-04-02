use syscalls::{SyscallArgs, syscall};
use std::env;
use nix::{libc::{ptrace}, sys::wait::{self, waitpid}};
mod tracer;

const PTRACE_SEIZE: usize = 0x4206;
const PTRACE_SYSCALL: usize = 24;
const PTRACE_ATTACH: usize = 16;
const PTRACE_GETREGS: usize = 12;

fn main() {
    let args: Vec<String> = env::args().collect();
    let pid: usize = args.get(1).unwrap().parse().unwrap();

    let ptrace_syscall_num = syscalls::Sysno::new(101).expect("Failed to get ptrace syscall num");

    let mut syscall_args = SyscallArgs::new(
        PTRACE_ATTACH, pid,  0, 0, 0, 0);

    let nix_pid: nix::unistd::Pid = nix::unistd::Pid::from_raw(pid as i32);

    unsafe {
        println!("seizing pid {}", pid);
        let _ = syscall(ptrace_syscall_num, &syscall_args)
         .expect("Failed to send syscall");

        syscall_args = SyscallArgs::new(
         PTRACE_SYSCALL, pid, 0, 0, 0, 0);

        waitpid(nix_pid, None)
         .expect("WaitPID failed");

        let res = syscall(ptrace_syscall_num, &syscall_args);
        if let Err(e) = res {
            dbg!(e);
        }

    }

    println!("waiting for syscall");

    waitpid(nix_pid, None)
     .expect("WaitPID failed");

    println!("syscall received");

    let regs = Regs::default();
    let regs_addr= std::ptr::from_ref(&regs).addr();

    unsafe {
        syscall_args = SyscallArgs::new(
         PTRACE_GETREGS, pid, 0, regs_addr, 0, 0);

        let res = syscall(ptrace_syscall_num, &syscall_args);
        if let Err(e) = res {
            dbg!(e);
        }
    }

    dbg!(regs);

}
