use core::ptr;

use sdl3_sys::video::{
    SDL_WINDOW_ALWAYS_ON_TOP, SDL_WINDOW_BORDERLESS, SDL_WINDOW_FULLSCREEN, SDL_WINDOW_HIDDEN,
    SDL_WINDOW_HIGH_PIXEL_DENSITY, SDL_WINDOW_KEYBOARD_GRABBED, SDL_WINDOW_MAXIMIZED,
    SDL_WINDOW_MINIMIZED, SDL_WINDOW_MOUSE_GRABBED, SDL_WINDOW_MOUSE_RELATIVE_MODE,
    SDL_WINDOW_NOT_FOCUSABLE, SDL_WINDOW_RESIZABLE, SDL_WINDOW_TRANSPARENT, SDL_WINDOW_UTILITY,
    SDL_Window, SDL_WindowFlags,
};

#[derive(Default)]
#[derive(Debug, Clone, Copy)]
pub enum Fullscreen {
    #[default]
    Borderless,
    Exclusive {
        width: u32,
        height: u32,
        refresh_rate: f32,
    },
}

#[derive(Default)]
#[derive(Debug, Clone, Copy)]
#[derive(PartialEq, PartialOrd)]
pub enum WindowState {
    #[default]
    Windowed,
    Maximized,
    Minimized,
    Fullscreen,
}

impl From<WindowState> for SDL_WindowFlags {
    fn from(s: WindowState) -> Self {
        match s {
            WindowState::Windowed => SDL_WindowFlags(0),
            WindowState::Maximized => SDL_WINDOW_MAXIMIZED,
            WindowState::Minimized => SDL_WINDOW_MINIMIZED,
            WindowState::Fullscreen => SDL_WINDOW_FULLSCREEN,
        }
    }
}

#[derive(Debug, Clone, Copy)]
pub struct WindowFlags {
    pub state: WindowState,
    pub hidden: bool,
    pub resizable: bool,
    pub decorated: bool,
    pub always_on_top: bool,
    pub utility: bool,
    pub transparent: bool,
    pub focusable: bool,
    pub high_pixel_density: bool,
    pub mouse_grabbed: bool,
    pub keyboard_grabbed: bool,
    pub relative_mouse: bool,
}

impl Default for WindowFlags {
    fn default() -> Self {
        Self {
            state: WindowState::default(),
            hidden: false,
            resizable: false,
            decorated: true,
            always_on_top: false,
            utility: false,
            transparent: false,
            focusable: true,
            high_pixel_density: false,
            mouse_grabbed: false,
            keyboard_grabbed: false,
            relative_mouse: false,
        }
    }
}

impl From<WindowFlags> for SDL_WindowFlags {
    fn from(f: WindowFlags) -> Self {
        let mut out = SDL_WindowFlags::default();

        out |= f.state.into();

        if f.hidden {
            out |= SDL_WINDOW_HIDDEN;
        }

        if f.resizable {
            out |= SDL_WINDOW_RESIZABLE;
        }

        if !f.decorated {
            out |= SDL_WINDOW_BORDERLESS;
        }

        if f.always_on_top {
            out |= SDL_WINDOW_ALWAYS_ON_TOP;
        }

        if f.utility {
            out |= SDL_WINDOW_UTILITY;
        }

        if f.transparent {
            out |= SDL_WINDOW_TRANSPARENT;
        }

        if !f.focusable {
            out |= SDL_WINDOW_NOT_FOCUSABLE;
        }

        if f.high_pixel_density {
            out |= SDL_WINDOW_HIGH_PIXEL_DENSITY;
        }

        if f.mouse_grabbed {
            out |= SDL_WINDOW_MOUSE_GRABBED;
        }

        if f.keyboard_grabbed {
            out |= SDL_WINDOW_KEYBOARD_GRABBED;
        }

        if f.relative_mouse {
            out |= SDL_WINDOW_MOUSE_RELATIVE_MODE;
        }

        out
    }
}

impl From<SDL_WindowFlags> for WindowFlags {
    fn from(f: SDL_WindowFlags) -> Self {
        let has = |flag: SDL_WindowFlags| (f & flag) == flag;

        let state = if has(SDL_WINDOW_FULLSCREEN) {
            WindowState::Fullscreen
        } else if has(SDL_WINDOW_MAXIMIZED) {
            WindowState::Maximized
        } else if has(SDL_WINDOW_MINIMIZED) {
            WindowState::Minimized
        } else {
            WindowState::Windowed
        };

        Self {
            state,
            hidden: has(SDL_WINDOW_HIDDEN),
            resizable: has(SDL_WINDOW_RESIZABLE),
            decorated: !has(SDL_WINDOW_BORDERLESS),
            always_on_top: has(SDL_WINDOW_ALWAYS_ON_TOP),
            utility: has(SDL_WINDOW_UTILITY),
            transparent: has(SDL_WINDOW_TRANSPARENT),
            focusable: !has(SDL_WINDOW_NOT_FOCUSABLE),
            high_pixel_density: has(SDL_WINDOW_HIGH_PIXEL_DENSITY),
            mouse_grabbed: has(SDL_WINDOW_MOUSE_GRABBED),
            keyboard_grabbed: has(SDL_WINDOW_KEYBOARD_GRABBED),
            relative_mouse: has(SDL_WINDOW_MOUSE_RELATIVE_MODE),
        }
    }
}

pub struct Window {
    raw: ptr::NonNull<SDL_Window>,
}
