

#[derive(Default, Debug)]
#[repr(C)]
pub struct Regs {
  r15: usize,
  r14: usize,
  r13: usize,
  r12: usize,
  rbp: usize,
  rbx: usize,
  r11: usize,
  r10: usize,
  r9: usize,
  r8: usize,
  rax: usize,
  rcx: usize,
  rdx: usize,
  rsi: usize,
  rdi: usize,
  orig_rax: usize,
  rip: usize,
  cs: usize,
  eflags: usize,
  rsp: usize,
  ss: usize,
  fs_base: usize,
  gs_base: usize,
  ds: usize,
  es: usize,
  fs: usize,
  gs: usize,
}

