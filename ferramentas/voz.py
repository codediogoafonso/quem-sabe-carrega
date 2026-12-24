"""Gera dados/voz.bin: a voz do Tony (falas e perguntas), em ADPCM de 4 bits a 22 050 Hz.

Uso: python ferramentas/voz.py modelo.onnx saida.bin
"""
import re, struct, sys
import numpy as np

CHAVE = b"quemsabecarrega"


def fnv(texto):
    h = 2166136261
    for c in texto.encode():
        h = ((h ^ c) * 16777619) & 0xFFFFFFFF
    return h


def textos():
    """Pares (texto que identifica a fala, texto a dizer)."""
    for linha in open("dados/falas.txt", encoding="utf8"):
        linha = linha.strip()
        if linha and linha[0] != "@":
            mostra, _, diz = linha.partition("||")
            yield mostra, diz or mostra
    bruto = open("dados/perguntas.bin", "rb").read()
    limpo = bytes(c ^ CHAVE[i % len(CHAVE)] ^ (i * 7 & 255) for i, c in enumerate(bruto)).decode()
    for linha in limpo.split("\n"):
        campos = linha.split("|")
        if campos[0] not in ("T", ""):
            yield campos[2], campos[2]


def dizer(t):
    t = re.sub(r"\bD\. ", "Dom ", t).replace("EUA", "Estados Unidos").replace("...", ", ")
    return re.sub(r'["“”]', "", t)


PASSOS = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767]
INDICES = [-1, -1, -1, -1, 2, 4, 6, 8]


def adpcm(x):
    pred = ind = 0
    fora = bytearray((len(x) + 1) // 2)
    for i, v in enumerate(x.tolist()):
        p = PASSOS[ind]
        d = v - pred
        c = 8 if d < 0 else 0
        d = abs(d)
        r = p >> 3
        if d >= p: c |= 4; d -= p; r += p
        if d >= p >> 1: c |= 2; d -= p >> 1; r += p >> 1
        if d >= p >> 2: c |= 1; r += p >> 2
        pred = max(-32768, min(32767, pred - r if c & 8 else pred + r))
        ind = max(0, min(88, ind + INDICES[c & 7]))
        fora[i >> 1] |= c << (4 * (i & 1))
    return bytes(fora)


def arranja(x):
    """Tira silêncios das pontas e nivela o volume."""
    x = x.astype(np.float32)
    forte = np.flatnonzero(np.abs(x) > 350)
    if len(forte):
        x = x[max(0, forte[0] - 500): forte[-1] + 1800]
    ref = np.percentile(np.abs(x), 97) or 1
    x = np.tanh(x * (11500 / ref) / 26000) * 26000
    n = min(400, len(x) // 4)
    x[-n:] *= np.linspace(1, 0, n)
    return x.astype(np.int16)


def main(modelo, saida):
    from piper_tts import PiperVoice, SynthesisConfig
    voz = PiperVoice.load(modelo)
    assert voz.config.sample_rate == 22050
    cfg = SynthesisConfig(length_scale=1.22, sentence_silence=0.25)
    partes, tabela, pos, total = [], [], 0, 0
    vistos = set()
    for chave, diz in textos():
        h = fnv(chave)
        if h in vistos:
            continue
        vistos.add(h)
        som = np.concatenate([np.frombuffer(c.audio_int16_bytes, np.int16) for c in voz.synthesize(dizer(diz), syn_config=cfg)])
        som = arranja(som)
        seg = len(som) / 22050
        if not 0.4 < seg < 16:
            print("duração estranha:", round(seg, 1), "s, chave", h)
        b = adpcm(som)
        tabela.append((h, pos, len(som)))
        partes.append(b)
        pos += len(b)
        total += seg
    with open(saida, "wb") as f:
        f.write(struct.pack("<II", 0x31565351, len(tabela)))
        for t in tabela:
            f.write(struct.pack("<III", *t))
        f.write(b"".join(partes))
    print(len(tabela), "falas,", round(total / 60, 1), "minutos,", round(pos / 1e6, 1), "MB")


if __name__ == "__main__":
    main(*sys.argv[1:3])
