import struct

units = [
    # *| type id |*| name |*| hp |*| speed |*| damage |*| cost |*
    (0, "basic", 100, 1, 1, 5),
    (1, "fast", 50, 2, 1, 7),
    (2, "tank", 200, 1, 2, 10)
]


with open('units.dat', 'wb') as data_f:
    for u in units:
        packed = struct.pack("<i32sifii", u[0], u[1].encode('utf-8'), u[2], u[3], u[4], u[5])
        data_f.write(packed)