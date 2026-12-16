"""_开源声明
龙邱云台控制代码开源发布，
欢迎用于科研、学习及产品开发。
复制、修改、分发时请保留本声明，
不构成任何形式的质量或适用性担保。
--------------------------------------------------------------
所有多字节数值均为小端序。例如 0x0708 → 字节序 08 07 00 00。

"""
    

import struct
import serial

SOF = b"\xAA\x55"


def checksum(frame_without_check: bytes) -> int:
    return (sum(frame_without_check) + 1) & 0xFF


def build_frame(addr: int, cmd: int, data: bytes = b"") -> bytes:
    length = 2 + 1 + 1 + 1 + len(data) + 1
    frame = bytes([0xAA, 0x55, length, addr & 0xFF, cmd & 0xFF]) + data
    return frame + bytes([checksum(frame)])


def read_frame(port: serial.Serial, timeout_s: float = 0.5) -> bytes:
    old_timeout = port.timeout
    port.timeout = timeout_s
    try:
        while True:
            b = port.read(1)
            if not b:
                raise TimeoutError("no frame header")
            if b[0] == 0xAA:
                b2 = port.read(1)
                if b2 == b"\x55":
                    break
        length_b = port.read(1)
        if not length_b:
            raise TimeoutError("missing length")
        length = length_b[0]
        rest = port.read(length - 3)
        if len(rest) != length - 3:
            raise TimeoutError("incomplete frame")
        frame = b"\xAA\x55" + length_b + rest
        if checksum(frame[:-1]) != frame[-1]:
            raise ValueError("checksum error")
        return frame
    finally:
        port.timeout = old_timeout


def enable(addr: int, en: bool) -> bytes:
    return build_frame(addr, 0x10, bytes([0xA5, 0x01 if en else 0x00, 0x00]))


def speed(addr: int, rpm: float, direction: int = 0, acc: int = 30, sync: int = 0) -> bytes:
    speed_value = int(round(rpm * 60))
    data = bytes([direction & 0xFF])
    data += struct.pack("<i", speed_value)
    data += struct.pack("<H", acc)
    data += bytes([sync & 0xFF])
    return build_frame(addr, 0x20, data)


def position(
    addr: int,
    degree: float,
    cruise_rpm: float = 20,
    direction: int = 0,
    relative: bool = False,
    sync: int = 0,
) -> bytes:
    cruise_value = int(round(cruise_rpm * 60))
    pos_value = int(round(degree * 100))
    data = bytes([direction & 0xFF])
    data += struct.pack("<i", cruise_value)
    data += struct.pack("<H", 0)  # ACC 字段当前固件未使用，填 0
    data += struct.pack("<i", pos_value)
    data += bytes([0x01 if relative else 0x00, sync & 0xFF])
    return build_frame(addr, 0x21, data)


def stop(addr: int, emergency: bool = False) -> bytes:
    return build_frame(addr, 0x22, bytes([0xA5, 0x01 if emergency else 0x00, 0x00]))


def parse_ack(frame: bytes) -> tuple[int, int, int]:
    if len(frame) < 7 or frame[0:2] != SOF:
        raise ValueError("invalid frame")
    return frame[3], frame[4], frame[5]  # addr, cmd, ack


if __name__ == "__main__":
    with serial.Serial("COM3", 115200, bytesize=8, parity="N", stopbits=1, timeout=0.5) as ser:
        ser.write(enable(0x01, True))
        print(read_frame(ser).hex(" ").upper())
        ser.write(speed(0x01, rpm=30, direction=0, acc=30, sync=0))
        print(read_frame(ser).hex(" ").upper())
        ser.write(stop(0x01, emergency=False))
        print(read_frame(ser).hex(" ").upper())
