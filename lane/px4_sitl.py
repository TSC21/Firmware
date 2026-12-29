"""PX4 SITL as an object of a Python program: PX4's topics by name, in step with the simulation. Standard library only.

There is no generated code and no message definition in here. PX4 sends the definitions when the program connects.
The protocol: src/modules/simulation/simulator_link/link_protocol.hpp
"""
import os, re, socket, struct, subprocess, time

CODES = {'int8_t': 'b', 'uint8_t': 'B', 'bool': '?', 'char': 'c', 'int16_t': 'h', 'uint16_t': 'H', 'int32_t': 'i', 'uint32_t': 'I',
         'int64_t': 'q', 'uint64_t': 'Q', 'float': 'f', 'double': 'd'}
SYNC = bytes((8, 0, ord('S'), 0x2F, 0x73, 0x13, 0x20, 0x25, 0x0C, 0xBB, 0x12))  # begins every turn


class Refused(Exception):
    pass


class Px4:
    def __init__(self, build_dir, work_dir, instance=0, model='none_iris', network=False, **environment):
        os.makedirs(work_dir, exist_ok=True)
        self.formats, self.topics, self.numbers, self.info, self.log = {}, {}, {}, {}, []
        self.sequence, self.turn, self.now = 0, bytearray(), 0
        with socket.create_server(('127.0.0.1', 0)) as listener, open(f'{work_dir}/px4.log', 'w') as log:
            variables = {'PX4_SIM_PORT': str(listener.getsockname()[1]), 'PX4_SIM_MODEL': model, **({} if network else {'PX4_SIM_NETWORK': 'none', 'PX4_ROS2_MIDDLEWARE': 'none'})}
            self.process = subprocess.Popen([os.path.abspath(build_dir) + '/bin/px4', '-d', '-i', str(instance), '-w', work_dir, os.path.abspath(build_dir) + '/etc'],
                                            env={**os.environ, **variables, **environment}, stdin=subprocess.DEVNULL, stdout=log, stderr=log)
            listener.settimeout(.05)
            while True:  # px4 that cannot start ends without a connection
                try:
                    self.link, _ = listener.accept()
                    break
                except TimeoutError:
                    if self.process.poll() is not None:
                        raise EOFError(f'px4 has ended with exit code {self.process.returncode}') from None
        self.link.settimeout(None)
        self.link.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        self.stream = self.link.makefile('rb')
        if self.stream.read(16)[:4] != b'ULog':
            raise Refused('this is not PX4')
        self._read(greeting=True)

    def open(self, read=(), write=(), write_instance=()):
        """Say which topics the program reads and writes. Returns when PX4 has booted"""
        for access, names in ((b'r', read), (b'w', write), (b'i', write_instance)):
            for name in names:
                self._add('w', access + b'\0' + name.encode())
        self._exchange(0)
        missing = [text for text in self.log if text.startswith('no topic')]
        if missing:
            raise Refused(', '.join(missing))
        self._exchange(0)

    def publish(self, topic, **fields):
        number, layout, size = self.topics[topic]
        message = bytearray(size + 8)
        for name, value in fields.items():
            code, offset = layout[name]
            struct.pack_into(code, message, offset, *(value if isinstance(value, (list, tuple)) else (value,)))
        self._add('D', struct.pack('<H', number) + message[:size])

    def set_parameter(self, name, value):
        self._add('P', self._key(f'{"float" if isinstance(value, float) else "int32_t"} {name}') + struct.pack('<f' if isinstance(value, float) else '<i', value))

    def step(self, time_us):
        """@return the new samples as {topic: [{field: value}, ...]}"""
        return self._exchange(time_us)

    def _key(self, text):
        return bytes([len(text)]) + text.encode()

    def _add(self, kind, content):
        if not self.turn:
            self.turn += SYNC
        self.turn += struct.pack('<HB', len(content), ord(kind)) + content

    def _exchange(self, time_us):
        self.sequence += 1
        self._add('s', struct.pack('<QIB', time_us, self.sequence, 0))
        self.link.sendall(self.turn)
        self.turn.clear()
        return self._read()

    def _read(self, greeting=False):
        samples = {}
        if not greeting and self.stream.read(len(SYNC)) not in (SYNC, b''):
            raise Refused('PX4 sends something that is not the protocol of the link')
        while True:
            header = self.stream.read(3)
            if len(header) < 3:
                raise EOFError(f'px4 has ended with exit code {self.process.wait()}')
            size, kind = struct.unpack('<HB', header)
            content = self.stream.read(size)
            kind = chr(kind)
            if kind == 'D':
                topic, layout = self.numbers[struct.unpack_from('<H', content)[0]]
                padded = content[2:] + bytes(8)
                samples.setdefault(topic, []).append({name: self._value(code, struct.unpack_from(code, padded, offset)) for name, (code, offset) in layout.items()})
            elif kind == 'F':
                name, _, fields = content.decode().partition(':')
                self.formats[name] = fields
            elif kind == 'A':
                number, name = struct.unpack_from('<H', content, 1)[0], content[3:].decode()
                layout = {}
                size = self._layout(name, layout, '', 0)
                padding = re.search(r'uint8_t\[(\d+)\] _padding\d+;$', self.formats[name])
                self.topics[name] = (number, layout, size - (int(padding.group(1)) if padding else 0))
                self.numbers[number] = (name, layout)
            elif kind in 'IP':
                key, value = content[1:1 + content[0]].decode(), content[1 + content[0]:]
                self.info[key.split()[-1]] = value
            elif kind == 'L':
                self.log.append(content[9:].decode())
            elif kind == 's':
                self.now, _, status = struct.unpack('<QIB', content)
                if status:
                    raise Refused(self.log[-1])
                return samples

    @staticmethod
    def _value(code, values):
        return b''.join(values).split(b'\0')[0].decode(errors='replace') if code[-1] == 'c' else (values[0] if len(values) == 1 else values)

    def _layout(self, name, layout, prefix, offset):
        for kind, count, field in re.findall(r'(\w+)(?:\[(\d+)\])? (\w+);', self.formats[name]):
            if kind in CODES:
                code = f'<{count}{CODES[kind]}'
                if not field.startswith('_padding'):
                    layout[prefix + field] = (code, offset)
                offset += struct.calcsize(code)
            else:
                for i in range(int(count or 1)):
                    offset = self._layout(kind, layout, f'{prefix}{field}.{i}.', offset)
        return offset

    def stop(self):
        """PX4 ends with the connection. @return its exit code"""
        self.stream.close()
        self.link.close()
        return self.process.wait(30)
