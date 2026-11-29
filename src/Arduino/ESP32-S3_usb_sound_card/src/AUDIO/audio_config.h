/*
 * audio_config.h - parametry toru audio (źródło -> FIFO -> drift -> wyjście).
 * Parametry analizatora widma: DSP/dsp_config.h.
 */
#ifndef AUDIO_CONFIG_H
#define AUDIO_CONFIG_H

/* ---- Format strumienia (stały dla całego toru; źródło musi dostarczać dokładnie taki PCM) ---- */
/* Częstotliwość próbkowania nie jest już stała: zmienia ją źródło w czasie pracy (host USB wybiera
 * format w Windows: Właściwości -> Zaawansowane). Tu: wartość startowa, lista obsługiwanych i maksimum.
 * Format: zawsze 16 bit stereo. Dla USB (UAC1, rdzeń arduino-esp32 3.3.x) sufit to 48 kHz:
 * USBAudioCard odrzuca więcej, a bufory TinyUSB są zbudowane w prekompilowanych bibliotekach rdzenia.
 * Wyższe częstotliwości (88,2 / 96 kHz) wymagają przebudowy rdzenia albo źródła innego niż USB UAC1. */
#define AUDIO_SAMPLE_RATE_DEFAULT  44100
#define AUDIO_SAMPLE_RATE_LIST     { 44100, 48000 }
#define AUDIO_SAMPLE_RATE_MAX      48000
#define AUDIO_SAMPLE_RATE       AUDIO_SAMPLE_RATE_DEFAULT   /* zgodność wsteczna: częstotliwość startowa */
#define AUDIO_CHANNELS          2
#define AUDIO_BITS              16
#define AUDIO_BYTES_PER_FRAME   (AUDIO_CHANNELS * (AUDIO_BITS / 8))

/* ---- Blok przetwarzania (tyle ramek żąda wyjście w jednym kroku) ---- */
#define AUDIO_BLOCK_FRAMES      256
#define AUDIO_BLOCK_BYTES       (AUDIO_BLOCK_FRAMES * AUDIO_BYTES_PER_FRAME)

/* ---- FIFO ---- */
#define AUDIO_FIFO_SIZE_BYTES   32768                       /* potęga 2; ok. 186 ms @44,1k, 85 ms @96k */
#define AUDIO_FIFO_TARGET_MS    46                          /* punkt pracy i próg startu w ms (stały czas, nie bajty) */
/* Cel dla częstotliwości startowej; dla bieżącej liczy go rdzeń (audio_manage.cpp) z AUDIO_FIFO_TARGET_MS. */
#define AUDIO_FIFO_TARGET_BYTES ((AUDIO_SAMPLE_RATE_DEFAULT * AUDIO_BYTES_PER_FRAME / 1000) * AUDIO_FIFO_TARGET_MS)

/* ---- Wybór źródła audio (kompilowany jeden) ---- */
#define AUDIO_SOURCE_USB        1
#define AUDIO_SOURCE_WIFI       2     /* miejsce na przyszłe źródło (audio_src_wifi.cpp) */
#define AUDIO_SOURCE            AUDIO_SOURCE_USB

/* ---- Okres odświeżania głośności ze źródła (ms); tylko AUDIO_VOLUME_SYNC ---- */
#ifndef AUDIO_VOL_POLL_MS
#define AUDIO_VOL_POLL_MS       50
#endif

/* ---- Tryb regulacji głośności (kompilowany jeden) ----
 * AUDIO_VOLUME_SYNC  - synchroniczny: głośność urządzenia jest sprzężona z suwakiem systemu (mikserem hosta).
 *                      Enkoder wysyła klawisze HID, a tor audio stosuje dB ustawione przez hosta.
 * AUDIO_VOLUME_ASYNC - asynchroniczny: enkoder reguluje wyłącznie głośność lokalną, podawaną do DAC.
 *                      Suwak i mute w systemie nie wpływają na dźwięk, a enkoder nie rusza suwaka systemu
 *                      (nie są wysyłane klawisze HID głośności/mute).
 * Wybór: zmień wartość AUDIO_VOLUME_MODE poniżej albo zdefiniuj ją w opcjach kompilacji
 * (np. -DAUDIO_VOLUME_MODE=AUDIO_VOLUME_ASYNC albo -DAUDIO_VOLUME_MODE=2). */
#define AUDIO_VOLUME_SYNC       1
#define AUDIO_VOLUME_ASYNC      2
#ifndef AUDIO_VOLUME_MODE
#define AUDIO_VOLUME_MODE       AUDIO_VOLUME_SYNC
#endif

#if ( AUDIO_VOLUME_MODE != AUDIO_VOLUME_SYNC ) && ( AUDIO_VOLUME_MODE != AUDIO_VOLUME_ASYNC )
  #error "AUDIO_VOLUME_MODE musi byc AUDIO_VOLUME_SYNC (1) albo AUDIO_VOLUME_ASYNC (2)"
#endif

#if AUDIO_VOLUME_MODE == AUDIO_VOLUME_ASYNC
/* Skala głośności lokalnej: poziomy 0..AUDIO_LOCAL_VOL_LEVELS-1, jeden tick enkodera = jeden poziom.
 * Poziom 0 = cisza, najwyższy poziom = 0 dB (pełna), każdy niższy o AUDIO_LOCAL_VOL_STEP_DB.
 * Przy domyślnych 32 poziomach i 2 dB najcichszy słyszalny poziom (1) to -60 dB. */
#ifndef AUDIO_LOCAL_VOL_LEVELS
#define AUDIO_LOCAL_VOL_LEVELS  32
#endif
#ifndef AUDIO_LOCAL_VOL_STEP_DB
#define AUDIO_LOCAL_VOL_STEP_DB 2.0f
#endif
#if AUDIO_LOCAL_VOL_LEVELS < 3
  #error "AUDIO_LOCAL_VOL_LEVELS musi byc >= 3"
#endif
#endif

#endif /* AUDIO_CONFIG_H */
