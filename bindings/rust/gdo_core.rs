extern "C" {
    pub fn gdo_init();
    pub fn gdo_version() -> *const std::os::raw::c_char;
}
