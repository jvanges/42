use std::sync::atomic::{AtomicI32, Ordering};

/// Unique donnée globale modifiable : le numéro du dernier signal reçu.
static SIGNAL_RECU: AtomicI32 = AtomicI32::new(0);

extern "C" fn enregistrer_signal(signal: libc::c_int) {
    SIGNAL_RECU.store(signal, Ordering::SeqCst);
}

pub fn installer() {
    unsafe {
        let mut action: libc::sigaction = std::mem::zeroed();
        action.sa_sigaction = enregistrer_signal as *const () as usize;
        action.sa_flags = 0;
        libc::sigemptyset(&mut action.sa_mask);
        libc::sigaction(libc::SIGINT, &action, std::ptr::null_mut());
        libc::signal(libc::SIGQUIT, libc::SIG_IGN);
    }
}

/// À appeler dans un processus fils juste avant `execve`.
pub fn restaurer_defauts() {
    unsafe {
        libc::signal(libc::SIGINT, libc::SIG_DFL);
        libc::signal(libc::SIGQUIT, libc::SIG_DFL);
    }
}

pub fn prendre() -> i32 {
    SIGNAL_RECU.swap(0, Ordering::SeqCst)
}
