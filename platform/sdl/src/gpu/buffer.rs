use core::{mem, ptr};

use sdl3_sys::gpu::{SDL_CreateGPUTransferBuffer, SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, SDL_GPUDevice, SDL_GPUTransferBuffer, SDL_GPUTransferBufferCreateInfo};

pub struct GPUTransferBuffer {
    device: *mut SDL_GPUDevice,
    raw: ptr::NonNull<SDL_GPUTransferBuffer>,
    capacity: u32,
}

impl GPUTransferBuffer {
    pub fn new(device: *mut SDL_GPUDevice, capacity: u32) -> Self {
        let capacity = capacity.max(1);
        let raw = unsafe {
            let mut info: SDL_GPUTransferBufferCreateInfo = mem::zeroed();

            info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
            info.size = capacity;

            ptr::NonNull::new(SDL_CreateGPUTransferBuffer(device, &info));
        }
    }
}
