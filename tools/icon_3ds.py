"""Ikon 48x48 dan spanduk 256x128 untuk Nintendo 3DS, gaya pastel yang sama dengan versi DS."""
import cairocffi as C, icons, math, struct, wave
hx = lambda h: [int(h[i:i + 2], 16) / 255 for i in (0, 2, 4)]
def book(c):
    c.set_source_rgb(*hx('98CDB9')); icons.star8(c, 16, 16, 15.4); c.set_fill_rule(C.FILL_RULE_WINDING); c.fill()
    def page(sg, dy=0):
        X = lambda x: 16 + sg * x; c.move_to(X(0), 12 + dy); c.curve_to(X(2.5), 9.9 + dy, X(6), 9.5 + dy, X(9), 10.3 + dy); c.line_to(X(9), 21 + dy); c.curve_to(X(6), 20.2 + dy, X(2.5), 20.6 + dy, X(0), 22.7 + dy); c.close_path()
    for col, dy in (('4F9883', 1.3), ('FFFDF6', 0)):
        c.set_source_rgb(*hx(col)); [(page(g, dy), c.fill()) for g in (1, -1)]
    c.set_source_rgb(*hx('8DBDAC')); c.set_line_width(.5); c.move_to(16, 12.2); c.line_to(16, 22.4); c.stroke()
    c.set_source_rgb(*hx('F0B96B')); c.move_to(20, 9.65); c.line_to(22.6, 9.75); c.line_to(22.6, 16.2); c.line_to(21.3, 15); c.line_to(20, 16.2); c.close_path(); c.fill()
def save(n, w, h, f, k=8):
    s = C.ImageSurface(C.FORMAT_ARGB32, w * k, h * k); c = C.Context(s); c.scale(k, k); f(c); s.write_to_png('/tmp/i.png'); from PIL import Image; Image.open('/tmp/i.png').convert('RGBA').resize((w, h), Image.LANCZOS).save(n)
def ic(c): c.set_source_rgb(*hx('D8EEE4')); c.paint(); c.translate(2, 2); c.scale(44 / 32, 44 / 32); book(c)
def bn(c):
    icons_rr(c, 6, 10, 244, 108, 22); c.set_source_rgb(*hx('D8EEE4')); c.fill(); c.save(); c.translate(20, 24); c.scale(80 / 32, 80 / 32); book(c); c.restore(); c.set_source_rgb(*hx('1F5A4C'))
    c.select_font_face('Inter', C.FONT_SLANT_NORMAL, C.FONT_WEIGHT_BOLD); c.set_font_size(32); c.move_to(112, 66); c.show_text('Tilawah'); c.select_font_face('Inter'); c.set_font_size(12.5); c.set_source_rgb(*hx('4F8474')); c.move_to(113, 86); c.show_text('Al-Qur’an & terjemah')
icons_rr = icons.rr; save('../meta/icon.png', 48, 48, ic); save('../meta/banner.png', 256, 128, bn, 4)
w = wave.open('../meta/hening.wav', 'wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(22050); w.writeframes(bytes(4 * 2205)); w.close()
