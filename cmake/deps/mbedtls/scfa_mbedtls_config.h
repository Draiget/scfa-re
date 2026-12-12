/* Mbed TLS options on top of its default mbedtls_config.h (issue #238),
 * included through MBEDTLS_USER_CONFIG_FILE for Mbed TLS and every user.
 *
 * libdatachannel's DTLS transport sets the DTLS-SRTP protection profiles
 * (use_srtp) even when it is built without media. */
#define MBEDTLS_SSL_DTLS_SRTP

/* Linux and macOS: HttpPosix.cpp runs TLS handshakes on several threads at once,
 * and TLS 1.3 keeps each handshake's keys in the PSA key store, which Mbed TLS
 * guards only with MBEDTLS_THREADING_C (its
 * docs/architecture/psa-thread-safety). Unguarded, one handshake can take
 * another's keys and fail. Windows has no pthreads; it would need
 * MBEDTLS_THREADING_ALT. */
#if !defined(_WIN32)
#define MBEDTLS_THREADING_C
#define MBEDTLS_THREADING_PTHREAD
#endif
