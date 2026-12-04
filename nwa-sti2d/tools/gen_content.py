#!/usr/bin/env python3
"""Generate src/content_data.c and src/content.h from content/*.txt.

Block format (blocks separated by a line '---'):
  category: Maths
  title: Loi d'Ohm
  keywords: ohm, resistance
  <blank line>
  body lines (ASCII only, 40 chars max per line)
"""
import glob, os, sys

MAX_LINE = 40
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")

def parse(text):
    fiches = []
    for block in text.split("\n---\n"):
        if not block.strip():
            continue
        head, _, body = block.partition("\n\n")
        meta = {"category": "", "title": "", "keywords": ""}
        for line in head.strip().split("\n"):
            k, _, v = line.partition(":")
            k = k.strip()
            if k not in meta:
                raise ValueError("cle inconnue: " + line)
            meta[k] = v.strip()
        if not meta["title"]:
            raise ValueError("titre vide")
        if not meta["category"]:
            raise ValueError("categorie vide pour " + meta["title"])
        body = body.strip("\n")
        for s in [meta["title"], meta["keywords"], body]:
            try:
                s.encode("ascii")
            except UnicodeEncodeError:
                raise ValueError("non ASCII dans: " + meta["title"])
        for line in body.split("\n"):
            if len(line) > MAX_LINE:
                raise ValueError("ligne > %d car. dans %s: %s" % (MAX_LINE, meta["title"], line))
        meta["body"] = body
        fiches.append(meta)
    return fiches

def cstr(s):
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'

def emit(fiches):
    c = ['#include "content.h"', "const Fiche FICHES[] = {"]
    for f in fiches:
        c.append("  {%s, %s, %s, %s}," % (cstr(f["category"]), cstr(f["title"]), cstr(f["keywords"]), cstr(f["body"])))
    c.append("};")
    c.append("const int FICHES_COUNT = %d;" % len(fiches))
    h = ["#ifndef CONTENT_H", "#define CONTENT_H",
         "typedef struct { const char *category; const char *title; const char *keywords; const char *body; } Fiche;",
         "extern const Fiche FICHES[];", "extern const int FICHES_COUNT;", "#endif"]
    return "\n".join(c) + "\n", "\n".join(h) + "\n"

def main():
    fiches = []
    for path in sorted(glob.glob(os.path.join(ROOT, "content", "*.txt"))):
        try:
            fiches += parse(open(path, encoding="utf-8").read())
        except ValueError as e:
            sys.exit("ERREUR %s: %s" % (os.path.basename(path), e))
    c, h = emit(fiches)
    open(os.path.join(ROOT, "src", "content_data.c"), "w").write(c)
    open(os.path.join(ROOT, "src", "content.h"), "w").write(h)
    print("%d fiches generees" % len(fiches))

if __name__ == "__main__":
    main()
