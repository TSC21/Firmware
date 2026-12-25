"""page.py PAGE LANGUAGE N: prints the N-th block of code in that language of a page of the devguide"""
import re, sys
blocks = re.findall(r"^( *)```%s\n(.*?)^\1```" % sys.argv[2], open(sys.argv[1], encoding="utf-8").read(), re.S | re.M)
sys.stdout.write(re.sub("(?m)^" + blocks[int(sys.argv[3])][0], "", blocks[int(sys.argv[3])][1]))
