<img src="images/banner.svg" alt="aes256-energy-c-vs-rust" width="100%">

### Measures how much energy the same encryption costs in C and in Rust on a Raspberry Pi 4.

**Status:** Finished. It was a course project that I did with a fellow student.

## Run it

For C you need gcc, make and the OpenSSL headers (`libssl-dev`). For Rust you need Cargo.

```bash
cd c && make && ./aes256
cd rust && cargo run --release
```

Both do 10 million rounds, which takes minutes. Add a number for a short run, such as `./aes256 100000` or `cargo run --release -- 100000`.

## What we measured

| Average of 10 runs | C with OpenSSL | Rust with aes-gcm |
| :-- | --: | --: |
| Time | 113 s | 247 s |
| Energy | 344 J | 758 J |
| Average power | 3.0 W | 3.1 W |

Rust took about 2.2 times as long and used about 2.2 times the energy. The power was almost the same, so the extra energy comes from the extra time. All 20 runs are in [results.csv](results.csv).

## What it can do

- Encrypts and decrypts one short text with AES-256-GCM, 10 million times
- Ran on a Raspberry Pi 4B with 8 GB, with the processor fixed at 1.8 GHz
- Measured with a Keweisi KWS-V20 USB meter between the charger and the Pi
- Built with `gcc -O3` and `cargo build --release`

## What is still open

- This compares two libraries, not two languages. OpenSSL has hand-written assembly, the Rust library does not work the same way
- The two programs are not equal: the Rust version makes a new nonce and turns the result into hex text every round
- It was one device and one meter, and the energy of the idle Pi is included
- The meter shows large steps, so small differences do not mean much

## Good to know

The key is written in the code and the C version uses the same nonce again. That is fine for a test and wrong for real data.

---

<sub>Made by [thatdudeyoudontknow](https://github.com/thatdudeyoudontknow)</sub>
