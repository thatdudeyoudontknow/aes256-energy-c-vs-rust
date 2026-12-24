use aes_gcm::{
    aead::{rand_core::RngCore, Aead, KeyInit, OsRng},
    Aes256Gcm, Key, Nonce,
};

/// Every run does this many encrypt + decrypt rounds. The experiment used 10 million.
const DEFAULT_LOOPS: u64 = 10_000_000;

fn main() {
    let loops = std::env::args()
        .nth(1)
        .map(|n| n.parse().expect("loops must be a number"))
        .unwrap_or(DEFAULT_LOOPS);

    // A fixed key is fine for a benchmark. Never do this with real data.
    let key_str = "thiskeystrmustbe32charlongtowork";
    let plaintext = "Rust vs C encryption energy consumption comparison";

    let mut encrypted_data = String::new();
    let mut decrypted_data = String::new();
    for _ in 0..loops {
        encrypted_data = encrypt(key_str, plaintext);
        decrypted_data = decrypt(key_str, &encrypted_data);
    }

    println!("Encrypted data: {}", encrypted_data);
    println!("Decrypted data: {}", decrypted_data);
}

fn encrypt(key_str: &str, plaintext: &str) -> String {
    let key = Key::<Aes256Gcm>::from_slice(key_str.as_bytes());
    let cipher = Aes256Gcm::new(key);

    let mut nonce_bytes = [0u8; 12];
    OsRng.fill_bytes(&mut nonce_bytes);
    let nonce = Nonce::from_slice(&nonce_bytes);

    let ciphertext = cipher
        .encrypt(nonce, plaintext.as_bytes())
        .expect("encryption failure!");

    let mut encrypted_data = nonce_bytes.to_vec();
    encrypted_data.extend_from_slice(&ciphertext);
    hex::encode(encrypted_data)
}

fn decrypt(key_str: &str, encrypted_hex: &str) -> String {
    let encrypted_data = hex::decode(encrypted_hex).expect("invalid hex string");
    let key = Key::<Aes256Gcm>::from_slice(key_str.as_bytes());
    let cipher = Aes256Gcm::new(key);

    let (nonce, ciphertext) = encrypted_data.split_at(12);
    let nonce = Nonce::from_slice(nonce);

    let plaintext = cipher
        .decrypt(nonce, ciphertext)
        .expect("decryption failure!");
    String::from_utf8(plaintext).expect("invalid UTF-8")
}
