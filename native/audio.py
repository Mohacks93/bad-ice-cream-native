"""Convert exported SWF audio to PCM WAV using the system libmpg123.
Usage: python3 audio.py [--source /tmp/exportbic/sounds] [--output assets/audio]
"""
import argparse
import ctypes as C
import ctypes.util
from pathlib import Path
import wave

FILES = {
    'duck':'4303.mp3','melt':'4305.mp3','endlevel':'4315.mp3','kick':'4283.mp3',
    'roll':'4285.mp3',
    'menu': '5093_MenuMusic.mp3', 'game': '5094_GameMusic.mp3',
    'win': '5095_WinMusic.mp3', 'lose': '5096_LoseMusic.mp3',
    'collect': '4287.mp3', 'ice': '4275.mp3',
    'break': '4277.mp3', 'select': '4289.mp3',
    'transition':'4311.mp3','popup':'4309.mp3','hurt':'4273.mp3','cherry':'4299.mp3',
    'arrow':'4301.mp3','electric':'4291.mp3','pound':'4293.mp3','slap':'4295.mp3','intro':'4313.mp3','pineapple':'4307.mp3','flower':'4297.mp3',
}

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--source', type=Path, default=Path('/tmp/exportbic/sounds'))
    parser.add_argument('--output', type=Path, default=Path('assets/audio'))
    args = parser.parse_args()
    lib = C.CDLL(ctypes.util.find_library('mpg123') or 'libmpg123.so.0')
    def bind(name, result, *params):
        fn = getattr(lib, name)
        fn.restype, fn.argtypes = result, list(params)
        return fn
    init = bind('mpg123_init', C.c_int)
    new = bind('mpg123_new', C.c_void_p, C.c_char_p, C.POINTER(C.c_int))
    open_file = bind('mpg123_open', C.c_int, C.c_void_p, C.c_char_p)
    getformat = bind('mpg123_getformat', C.c_int, C.c_void_p, C.POINTER(C.c_long), C.POINTER(C.c_int), C.POINTER(C.c_int))
    read = bind('mpg123_read', C.c_int, C.c_void_p, C.c_void_p, C.c_size_t, C.POINTER(C.c_size_t))
    delete = bind('mpg123_delete', None, C.c_void_p)
    exit_lib = bind('mpg123_exit', None)
    if init() != 0:
        raise RuntimeError('mpg123_init failed')
    args.output.mkdir(parents=True, exist_ok=True)
    try:
        for name, source in FILES.items():
            error = C.c_int()
            handle = new(None, C.byref(error))
            if not handle:
                raise RuntimeError(f'mpg123_new: {error.value}')
            try:
                if open_file(handle, bytes(args.source / source)) != 0:
                    raise RuntimeError(f'Cannot open {source}')
                rate, channels, encoding = C.c_long(), C.c_int(), C.c_int()
                if getformat(handle, C.byref(rate), C.byref(channels), C.byref(encoding)) != 0 or encoding.value != 0xd0:
                    raise RuntimeError(f'Expected signed 16-bit PCM for {source}: {encoding.value}')
                buf, done = C.create_string_buffer(16384), C.c_size_t()
                with wave.open(str(args.output / (name + '.wav')), 'wb') as out:
                    out.setparams((channels.value, 2, rate.value, 0, 'NONE', 'not compressed'))
                    while True:
                        status = read(handle, buf, len(buf), C.byref(done))
                        out.writeframesraw(buf.raw[:done.value])
                        if status == -12:
                            break
                        if status not in (0, -11):
                            raise RuntimeError(f'Decode error {status}: {source}')
                print(name, rate.value, channels.value)
            finally:
                delete(handle)
    finally:
        exit_lib()

if __name__ == '__main__':
    main()
