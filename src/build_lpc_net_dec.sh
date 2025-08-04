gcc -o lpcnet_dec_features \                                      
    lpcnet_dec_features.c \
    lpcnet_dec.c \
    ceps_codebooks.c \
    nnet.c nnet_data.c celt_lpc.c\
    common.c freq.c pitch.c kiss_fft.c\
    -I. -lm