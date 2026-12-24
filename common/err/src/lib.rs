#![no_std]
extern crate alloc;

use core::{error, fmt};

use alloc::string::String;

#[derive(Debug, Clone)]
pub enum KnError {
    Sdl(String),
}

impl fmt::Display for KnError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::Sdl(e) => write!(f, "SDL error: {}", e),
        }
    }
}

impl error::Error for KnError {}
