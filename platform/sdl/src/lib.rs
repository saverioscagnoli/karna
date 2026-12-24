#![no_std]
extern crate alloc;

mod gpu;
mod window;

use core::{
    ffi::CStr,
    marker::PhantomData,
    sync::atomic::{AtomicBool, Ordering},
};

use alloc::borrow::ToOwned;
use err::KnError;
use sdl3_sys::{
    error::SDL_GetError,
    init::{SDL_INIT_AUDIO, SDL_INIT_GAMEPAD, SDL_INIT_VIDEO, SDL_Init, SDL_Quit},
    version::{SDL_MAJOR_VERSION, SDL_MICRO_VERSION, SDL_MINOR_VERSION},
};

pub const fn versionnum(major: i32, minor: i32, patch: i32) -> i32 {
    major * 1_000_000 + minor * 1_000 + patch
}

pub const COMPILED_VERSION: i32 =
    versionnum(SDL_MAJOR_VERSION, SDL_MINOR_VERSION, SDL_MICRO_VERSION);

static SDL_ACTIVE: AtomicBool = AtomicBool::new(false);

pub struct Sdl(PhantomData<*const ()>);

impl Sdl {
    pub fn init() -> Result<Self, KnError> {
        if SDL_ACTIVE.swap(true, Ordering::AcqRel) {
            return Err(KnError::Sdl("SDL already initialized.".to_owned()));
        }

        unsafe {
            if !SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO) {
                return Err(KnError::Sdl(
                    CStr::from_ptr(SDL_GetError())
                        .to_string_lossy()
                        .into_owned(),
                ));
            }
        }

        Ok(Self(PhantomData))
    }
}

impl Drop for Sdl {
    fn drop(&mut self) {
        unsafe { SDL_Quit() };
        SDL_ACTIVE.store(false, Ordering::Release);
    }
}
