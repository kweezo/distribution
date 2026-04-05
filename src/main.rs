#![feature(generic_const_exprs)]
#[allow(incomplete_features)]
//#![feature(adt_const_params)]

use std::env;

use crate::tracer::Tracer;
mod tracer;
const _PTRACE_GETREGS: usize = 12;

#[tokio::main]
async fn main() {
    let args: Vec<String> = env::args().collect();

    let tracer = Tracer::new(args.get(1).unwrap().parse().unwrap());
    tracer.start().await.unwrap();
}
