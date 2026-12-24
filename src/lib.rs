use sdl3_sys::init::{SDL_INIT_VIDEO, SDL_Init};

pub fn init() {
    unsafe {
        SDL_Init(SDL_INIT_VIDEO);
    };
    println!("sdl3 initialized");
}
