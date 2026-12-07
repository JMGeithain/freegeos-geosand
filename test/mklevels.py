#!/usr/bin/env python3
"""Holt die Level aus GeoSand/slevels.goh als C-Strings (levels_gen.h)."""
import re, os
here = os.path.dirname(os.path.abspath(__file__))
s = open(os.path.join(here, '..', 'GeoSand', 'slevels.goh')).read()
lv = re.findall(r'@chunk char (Level\d+)\[\]\s*=\s*((?:"[^"]*"\s*)+);', s)
out = ['static const char *const levelSrc[] = {']
out += ['    %s,' % v.strip() for _, v in lv]
out += ['};', '#define NUM_LEVELS %d' % len(lv)]
open(os.path.join(here, 'levels_gen.h'), 'w').write('\n'.join(out) + '\n')
