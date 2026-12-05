/* Modo de contingencia para depuracao VISUAL; nao substitui a miniaudio. */
#ifndef SEMANA11_AUDIO_SILENCIOSO_H
#define SEMANA11_AUDIO_SILENCIOSO_H
#define MA_SUCCESS 0
#define MA_TRUE 1
#define MA_FALSE 0
typedef int ma_result;
typedef struct {int sem_audio;} ma_engine;
typedef struct {int sem_audio;} ma_sound;
static inline ma_result ma_engine_init(void*o,ma_engine*m){(void)o;(void)m;return -1;}
static inline void ma_engine_uninit(ma_engine*m){(void)m;}
static inline ma_result ma_engine_play_sound(ma_engine*m,const char*f,void*x){(void)m;(void)f;(void)x;return -1;}
static inline ma_result ma_sound_init_from_file(ma_engine*m,const char*f,unsigned a,void*b,void*c,ma_sound*s){(void)m;(void)f;(void)a;(void)b;(void)c;(void)s;return -1;}
static inline void ma_sound_set_looping(ma_sound*m,int b){(void)m;(void)b;}
static inline void ma_sound_set_volume(ma_sound*m,float b){(void)m;(void)b;}
static inline void ma_sound_set_spatialization_enabled(ma_sound*m,int b){(void)m;(void)b;}
static inline void ma_sound_set_min_distance(ma_sound*m,float v){(void)m;(void)v;}
static inline void ma_sound_set_max_distance(ma_sound*m,float v){(void)m;(void)v;}
static inline void ma_sound_set_rolloff(ma_sound*m,float v){(void)m;(void)v;}
static inline void ma_sound_set_position(ma_sound*m,float x,float y,float z){(void)m;(void)x;(void)y;(void)z;}
static inline void ma_engine_listener_set_position(ma_engine*m,int i,float x,float y,float z){(void)m;(void)i;(void)x;(void)y;(void)z;}
static inline void ma_engine_listener_set_direction(ma_engine*m,int i,float x,float y,float z){(void)m;(void)i;(void)x;(void)y;(void)z;}
static inline ma_result ma_sound_start(ma_sound*m){(void)m;return -1;}
static inline void ma_sound_uninit(ma_sound*m){(void)m;}
#endif
