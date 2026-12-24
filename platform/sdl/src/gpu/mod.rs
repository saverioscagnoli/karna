mod buffer;

use core::ptr;

use sdl3_sys::gpu::SDL_GPUDevice;

const STAGING_CAPACITY: u32 = 64 * 1024;

struct DeviceInner {
    raw: ptr::NonNull<SDL_GPUDevice>,
}
