#!/usr/bin/env python3
# Genera los sprites provisionales (PNG), la tabla de sprites y recursos.qrc.
# Uso (desde la carpeta Resources):  python3 generar_recursos.py     (requiere Pillow)
# Para usar sus propias imágenes basta reemplazar cada PNG conservando el nombre y recompilar.
import math, os
from PIL import Image, ImageDraw
R = os.path.dirname(os.path.abspath(__file__))
T = []   # (nombre, archivo, (w,h), clase, nivel)
def save(img, rel, nombre, clase, nivel):
    p = os.path.join(R, rel); os.makedirs(os.path.dirname(p), exist_ok=True); img.save(p)
    T.append((nombre, rel, img.size, clase, nivel))

def fondo1():
    w, h = 960, 540; im = Image.new("RGB", (w, h)); d = ImageDraw.Draw(im)
    for y in range(h):
        t = y / h; d.line([(0, y), (w, y)], fill=(int(250-60*t), int(200-70*t), int(140+20*t)))
    d.ellipse([700, 60, 790, 150], fill=(255, 235, 170))
    for k, (col, base, amp) in enumerate([((120, 90, 110), 380, 70), ((80, 60, 90), 440, 45)]):
        pts = [(x, base - amp * (0.5 + 0.5 * math.sin(2 * math.pi * (x / w) * (k + 2) + k))) for x in range(0, w + 1, 8)]
        d.polygon(pts + [(w, h), (0, h)], fill=col)
    for x in range(0, w, 160):
        d.rectangle([x+40, 400, x+90, 440], fill=(150, 40, 40)); d.polygon([(x+30, 400), (x+65, 372), (x+100, 400)], fill=(60, 30, 30))
    return im
def fondo2():
    w, h = 960, 540; im = Image.new("RGB", (w, h), (70, 40, 40)); d = ImageDraw.Draw(im)
    d.rectangle([0, 0, w, 330], fill=(120, 80, 60)); d.rectangle([0, 330, w, h], fill=(90, 55, 40))
    for x in range(40, w, 160): d.rectangle([x, 20, x+40, 330], fill=(160, 120, 80))
    for i in range(7): d.arc([60+i*20, 330+i*8, w-60-i*20, 520], 180, 360, fill=(200, 160, 90), width=2)
    d.rectangle([0, 0, w, 14], fill=(200, 160, 60)); d.rectangle([0, 326, w, 334], fill=(200, 160, 60))
    return im
def mulan(pose):
    """Seis poses: reposo, c1, c2 (caminar), salto, victoria, derrota."""
    im = Image.new("RGBA", (64, 64), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    skin, robe, dark = (245, 215, 180), (190, 40, 50), (60, 40, 40)
    dy = 6 if pose == "derrota" else 0            # derrota: encorvada
    # piernas
    if pose in ("c1", "c2"):
        s = -6 if pose == "c1" else 6
        d.rectangle([24+s, 46, 30+s, 62], fill=dark); d.rectangle([34-s, 46, 40-s, 62], fill=dark)
    elif pose == "salto":
        d.rectangle([20, 46, 28, 56], fill=dark); d.rectangle([36, 46, 44, 56], fill=dark); d.rectangle([14, 52, 28, 58], fill=dark); d.rectangle([36, 52, 50, 58], fill=dark)
    else:
        d.rectangle([25, 46+dy, 31, 62], fill=dark); d.rectangle([33, 46+dy, 39, 62], fill=dark)
    # cuerpo
    d.polygon([(20, 46+dy), (44, 46+dy), (40, 24+dy), (24, 24+dy)], fill=robe); d.rectangle([22, 36+dy, 42, 40+dy], fill=(230, 190, 60))
    # brazos
    if pose == "victoria":
        d.line([(24, 28), (12, 8)], fill=skin, width=5); d.line([(40, 28), (52, 8)], fill=skin, width=5)
    elif pose == "salto":
        d.line([(24, 28), (10, 18)], fill=skin, width=5); d.line([(40, 28), (54, 18)], fill=skin, width=5)
    elif pose in ("c1", "c2"):
        a = 8 if pose == "c1" else -8
        d.line([(24, 28), (18, 42+a)], fill=skin, width=5); d.line([(40, 28), (46, 42-a)], fill=skin, width=5)
    elif pose == "derrota":
        d.line([(24, 32+dy), (20, 52)], fill=skin, width=5); d.line([(40, 32+dy), (44, 52)], fill=skin, width=5)
    else:
        d.line([(24, 28), (19, 44)], fill=skin, width=5); d.line([(40, 28), (45, 44)], fill=skin, width=5)
    # cabeza
    d.ellipse([22, 4+dy, 42, 26+dy], fill=skin); d.pieslice([20, 0+dy, 44, 22+dy], 180, 360, fill=(25, 20, 25))
    if pose == "derrota":
        for ex in (28, 35):
            d.line([(ex-2, 12+dy), (ex+2, 16+dy)], fill=(20, 20, 20), width=2); d.line([(ex-2, 16+dy), (ex+2, 12+dy)], fill=(20, 20, 20), width=2)
        d.arc([28, 19+dy, 38, 25+dy], 200, 340, fill=(120, 40, 40), width=2)
    else:
        d.ellipse([27, 13, 30, 16], fill=(20, 20, 20)); d.ellipse([34, 13, 37, 16], fill=(20, 20, 20))
        if pose == "victoria": d.arc([27, 15, 38, 24], 20, 160, fill=(150, 30, 30), width=2)
        else: d.line([(29, 20), (36, 20)], fill=(150, 30, 30), width=1)
    d.line([(28, 6+dy), (38, 6+dy)], fill=(200, 40, 40), width=2)
    return im
def mushu():
    im = Image.new("RGBA", (64, 64), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.ellipse([10, 22, 54, 58], fill=(220, 60, 40)); d.ellipse([34, 8, 58, 32], fill=(230, 80, 50))
    d.polygon([(40, 10), (44, 0), (48, 10)], fill=(250, 200, 60)); d.polygon([(48, 10), (53, 2), (55, 12)], fill=(250, 200, 60))
    d.ellipse([46, 15, 51, 20], fill=(255, 255, 255)); d.ellipse([48, 16, 50, 19], fill=(0, 0, 0))
    d.polygon([(10, 40), (0, 30), (4, 48)], fill=(200, 50, 40)); d.ellipse([20, 40, 44, 56], fill=(250, 210, 120))
    return im
def documento(col, n):
    im = Image.new("RGBA", (64, 80), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.rectangle([6, 4, 58, 76], fill=(250, 240, 210), outline=(110, 80, 40), width=3); d.rectangle([6, 4, 58, 22], fill=col)
    for y in range(32, 70, 9): d.line([(14, y), (50, y)], fill=(120, 100, 80), width=2)
    d.ellipse([40, 54, 56, 70], fill=(180, 30, 30)); d.text((29, 8), str(n), fill=(255, 255, 255))
    return im
def ladrillos(w, h, c1, c2):
    im = Image.new("RGB", (w, h), c1); d = ImageDraw.Draw(im); d.rectangle([0, 0, w-1, 6], fill=c2)
    for r, y in enumerate(range(8, h, 10)):
        for x in range(-(r % 2) * 16, w, 32): d.rectangle([x, y, x+30, y+8], outline=(60, 40, 30))
    return im
def obstaculo():
    im = Image.new("RGBA", (64, 64), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.rectangle([8, 16, 56, 62], fill=(120, 30, 30), outline=(40, 10, 10), width=3)
    for x in range(8, 56, 12): d.polygon([(x, 16), (x+6, 2), (x+12, 16)], fill=(200, 200, 210))
    d.text((14, 32), "BURO", fill=(255, 220, 160)); return im
def rep(col, n):
    im = Image.new("RGBA", (96, 120), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.rounded_rectangle([14, 60, 82, 116], 10, fill=col); d.rectangle([40, 60, 56, 116], fill=(240, 240, 240))
    d.ellipse([28, 8, 68, 52], fill=(240, 205, 170)); d.pieslice([26, 4, 70, 44], 180, 360, fill=(50, 40, 40))
    d.ellipse([39, 26, 45, 32], fill=(20, 20, 20)); d.ellipse([52, 26, 58, 32], fill=(20, 20, 20)); d.arc([38, 34, 58, 46], 20, 160, fill=(120, 40, 40), width=2)
    d.text((44, 80), str(n), fill=(255, 255, 255)); return im
def estrella(c):
    im = Image.new("RGBA", (64, 64), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    pts = [(32 + (28 if i % 2 == 0 else 12) * math.sin(i * math.pi / 5), 32 - (28 if i % 2 == 0 else 12) * math.cos(i * math.pi / 5)) for i in range(10)]
    d.polygon(pts, fill=c, outline=(255, 255, 255)); return im
def logo():
    im = Image.new("RGBA", (128, 128), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.ellipse([4, 4, 124, 124], fill=(150, 30, 40), outline=(230, 190, 70), width=6)
    d.rectangle([34, 34, 94, 94], fill=(245, 232, 200), outline=(110, 80, 40), width=3)
    for y in range(44, 88, 10): d.line([(42, y), (86, y)], fill=(100, 80, 60), width=3)
    return im

save(fondo1(), "Backgrounds/fondo_nivel1.png", "Fondo del nivel 1", "NivelPlataformas", "1")
save(fondo2(), "Backgrounds/fondo_nivel2.png", "Fondo del nivel 2", "NivelAsamblea", "2")
save(mulan("reposo"), "Characters/mulan_reposo.png", "Mulán en reposo", "Mulan", "1 y 2")
save(mulan("c1"), "Animations/mulan_caminar_1.png", "Mulán caminando (cuadro 1)", "Mulan", "1")
save(mulan("c2"), "Animations/mulan_caminar_2.png", "Mulán caminando (cuadro 2)", "Mulan", "1")
save(mulan("salto"), "Characters/mulan_salto.png", "Mulán saltando", "Mulan", "1")
save(mulan("victoria"), "Characters/mulan_victoria.png", "Mulán victoria", "Mulan", "1 y 2")
save(mulan("derrota"), "Characters/mulan_derrota.png", "Mulán derrota", "Mulan", "1 y 2")
save(mushu(), "Characters/mushu.png", "Mushu", "AgenteMushu", "1 y 2")
repcols = [(160, 50, 90), (50, 90, 170), (60, 60, 60), (40, 130, 90), (170, 50, 40), (110, 110, 150)]
for i in range(6): save(rep(repcols[i], i+1), "Characters/rep_%d.png" % (i+1), "Representante %d" % (i+1), "Representante", "2")
cols = [(200, 60, 60), (60, 120, 200), (60, 160, 90), (200, 150, 50), (140, 80, 180)]
for i in range(5): save(documento(cols[i], i+1), "Objects/doc_%d.png" % (i+1), "Documento %d" % (i+1), "Documento", "1 (y argumento en 2)")
save(ladrillos(512, 40, (70, 120, 60), (110, 190, 80)), "Objects/suelo.png", "Suelo", "Plataforma", "1")
save(ladrillos(128, 32, (150, 100, 70), (200, 150, 90)), "Objects/plataforma.png", "Plataforma flotante", "Plataforma", "1")
save(ladrillos(128, 32, (130, 70, 150), (190, 120, 210)), "Objects/plataforma_movil.png", "Plataforma móvil", "Plataforma", "1")
save(obstaculo(), "Objects/obstaculo.png", "Muro de burocracia", "Obstaculo", "1")
save(estrella((255, 215, 60)), "Effects/efecto_recoger.png", "Destello al recoger", "NivelPlataformas", "1")
save(estrella((90, 220, 120)), "Effects/efecto_apoyo.png", "Destello de apoyo", "NivelAsamblea", "2")
save(logo(), "UI/logo.png", "Logo del menú", "mainWindow", "Menú")

with open(os.path.join(R, "tabla_sprites.md"), "w", encoding="utf-8") as f:
    f.write("| Nombre | Archivo | Dimensiones | Clase que lo usa | Nivel |\n|---|---|---|---|---|\n")
    for n, a, s, c, l in T: f.write("| %s | Resources/%s | %dx%d | %s | %s |\n" % (n, a, s[0], s[1], c, l))
with open(os.path.join(R, "recursos.qrc"), "w") as f:
    f.write('<RCC>\n    <qresource prefix="/">\n' + "".join("        <file>%s</file>\n" % a for _, a, _, _, _ in T) + "        <file>UI/estilo.qss</file>\n    </qresource>\n</RCC>\n")
print(len(T), "sprites")
