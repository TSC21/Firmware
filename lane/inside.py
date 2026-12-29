"""PX4 inside of this Python program: the client px4_sitl.py with function calls in place of its socket"""
import ctypes, io, os
from px4_sitl import Px4, Refused


class Calls:
    """What px4_sitl.py needs of a socket and of a process"""
    def __init__(self, library): self.library, self.answer = library, io.BytesIO()
    def sendall(self, turn): self.exchange(bytes(turn))
    def read(self, size): return self.answer.read(size)
    def close(self): pass
    def wait(self, timeout=None): return self.returncode
    returncode = 0

    def exchange(self, turn):
        data, size = ctypes.POINTER(ctypes.c_uint8)(), ctypes.c_size_t()
        ended = self.library.px4_sitl_exchange(turn, ctypes.c_size_t(len(turn)), ctypes.byref(data), ctypes.byref(size))
        self.answer = io.BytesIO(b'' if ended else ctypes.string_at(data, size.value))


class Inside(Px4):
    def __init__(self, library, work_dir, instance=0, model='none_iris', network=False, etc=None, arguments=(), **environment):
        os.makedirs(work_dir, exist_ok=True)
        self.formats, self.topics, self.numbers, self.info, self.log = {}, {}, {}, {}, []
        self.sequence, self.turn, self.now = 0, bytearray(), 0
        library = os.path.abspath(library)
        etc = etc or os.path.dirname(os.path.dirname(library)) + '/etc'
        network = {} if network else {'PX4_SIM_NETWORK': 'none', 'PX4_ROS2_MIDDLEWARE': 'none'}
        variables = [f'{name}={value}'.encode() for name, value in {**os.environ, 'PX4_SIM_MODEL': model, **network, **environment}.items()]
        line = [a.encode() for a in arguments or (library, '-d', '-i', str(instance), '-w', os.path.abspath(work_dir), etc)]
        self.px4 = ctypes.CDLL(library)
        self.link = self.stream = self.process = Calls(self.px4)
        self.process.returncode = self.px4.px4_sitl_start(len(line), (ctypes.c_char_p * (len(line) + 1))(*line, None), (ctypes.c_char_p * (len(variables) + 1))(*variables, None))
        if self.process.returncode:
            raise EOFError(f'px4 has ended with exit code {self.process.returncode}')
        self.process.exchange(b'')
        if self.stream.read(16)[:4] != b'ULog':
            raise Refused('this is not PX4')
        self._read(greeting=True)
