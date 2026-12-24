#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/err.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Every run does this many encrypt + decrypt rounds. The experiment used 10 million. */
#define DEFAULT_LOOPS 10000000L

static void handle_errors(void) {
    ERR_print_errors_fp(stderr);
    abort();
}

static int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key,
                   unsigned char *iv, unsigned char *ciphertext, unsigned char *tag) {
    EVP_CIPHER_CTX *ctx;
    int len;
    int ciphertext_len;

    if (!(ctx = EVP_CIPHER_CTX_new())) handle_errors();
    if (1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL)) handle_errors();
    if (1 != EVP_EncryptInit_ex(ctx, NULL, NULL, key, iv)) handle_errors();
    if (1 != EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, plaintext_len)) handle_errors();
    ciphertext_len = len;
    if (1 != EVP_EncryptFinal_ex(ctx, ciphertext + len, &len)) handle_errors();
    ciphertext_len += len;
    if (1 != EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, tag)) handle_errors();

    EVP_CIPHER_CTX_free(ctx);
    return ciphertext_len;
}

static int decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key,
                   unsigned char *iv, unsigned char *tag, unsigned char *plaintext) {
    EVP_CIPHER_CTX *ctx;
    int len;
    int plaintext_len;
    int ret;

    if (!(ctx = EVP_CIPHER_CTX_new())) handle_errors();
    if (1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL)) handle_errors();
    if (1 != EVP_DecryptInit_ex(ctx, NULL, NULL, key, iv)) handle_errors();
    if (1 != EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, ciphertext_len)) handle_errors();
    plaintext_len = len;
    if (1 != EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, 16, tag)) handle_errors();
    ret = EVP_DecryptFinal_ex(ctx, plaintext + len, &len);

    EVP_CIPHER_CTX_free(ctx);
    return ret > 0 ? plaintext_len + len : -1;
}

int main(int argc, char **argv) {
    /* A fixed key and a reused iv are fine for a benchmark. Never do this with real data. */
    unsigned char *key = (unsigned char *)"thiskeystrmustbe32charlongtowork";
    unsigned char iv[12];
    unsigned char tag[16];
    unsigned char plaintext[] = "Rust vs C encryption energy consumption comparison";
    unsigned char ciphertext[128];
    unsigned char decryptedtext[128];
    int decryptedtext_len = 0, ciphertext_len = 0;
    long loops = argc > 1 ? atol(argv[1]) : DEFAULT_LOOPS;

    if (loops < 1) {
        fprintf(stderr, "Usage: %s [loops]\n", argv[0]);
        return 1;
    }
    if (!RAND_bytes(iv, sizeof(iv))) {
        fprintf(stderr, "Could not create random bytes.\n");
        return 1;
    }

    for (long i = 0; i < loops; i++) {
        ciphertext_len = encrypt(plaintext, (int)strlen((char *)plaintext), key, iv, ciphertext, tag);
        decryptedtext_len = decrypt(ciphertext, ciphertext_len, key, iv, tag, decryptedtext);
        if (decryptedtext_len < 0) {
            fprintf(stderr, "Decryption failed.\n");
            return 1;
        }
    }
    decryptedtext[decryptedtext_len] = '\0';

    printf("Ciphertext is:\n");
    BIO_dump_fp(stdout, (const char *)ciphertext, ciphertext_len);
    printf("Decrypted text is:\n%s\n", decryptedtext);
    return 0;
}
