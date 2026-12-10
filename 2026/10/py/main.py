# pyright: reportUnusedImport=false

from typing import List, Tuple, Optional, Callable, Dict, Deque, Mapping, MutableMapping, Set, DefaultDict

from collections import deque, defaultdict, Counter

import operator as op
import functools as ft
import itertools as it

import heapq as hq

from copy import deepcopy

import math as ma

from aoc import *



##  ===================================================  help  ===================================================
##
##  def remove_newline(l: str) -> str
##  def remove_last_empty(l: List[str], empty: str | None = None) -> List[str]
##
##  def parenlr(s: str, lp: str, rp: str) -> bool
##  def paren(s: str, p: str) -> bool
##  def unparenlr(s: str, lp: str, rp: str) -> str
##  def unparen(s: str, p: str) -> str
##  def unstring(s: str) -> str
##
##  def translate(char: U1, t: Dict[U1, U2]) -> U2
##  def translate_to_str(s: List[P], t: Dict[P, str]) -> str
##  def translate_from_str(s: str, t: Dict[str, V]) -> List[V]
##  def translate_str(s: str, t: Dict[str, str]) -> str
##  def translate_list(s: List[M1], t: Dict[M1, M2]) -> List[M2]
##
##  def first(l: List[T]) -> Tuple[T, List[T]]
##
##  def split(s: str, sep: str | None = None) -> List[str]
##  def split_multi(s: str, seps: List[str]) -> List[str]
##
##  def splitn(s: str) -> List[str]
##  def splitnn(s: str) -> List[str]
##  def splitc(s: str) -> List[str]
##  def splits(s: str) -> List[str]
##  def splitns(s: str) -> List[str]
##
##  def cut_n(s: str, seps: List[str]) -> List[str] | None
##
##  def cut2(s: str, sep1: str) -> Tuple[str, str] | None
##  def cut3(s: str, sep1: str, sep2: str) -> Tuple[str, str, str] | None
##  def cut4(s: str, sep1: str, sep2: str, sep3: str) -> Tuple[str, str, str, str] | None
##  def cut5(s: str, sep1: str, sep2: str, sep3: str, sep4: str) -> Tuple[str, str, str, str, str] | None
##  def cut6(s: str, sep1: str, sep2: str, sep3: str, sep4: str, sep5: str) -> Tuple[str, str, str, str, str, str] | None
##
##  def cut2u(s: str, sep1: str) -> Tuple[str, str]
##  def cut3u(s: str, sep1: str, sep2: str) -> Tuple[str, str, str]
##  def cut4u(s: str, sep1: str, sep2: str, sep3: str) -> Tuple[str, str, str, str]
##  def cut5u(s: str, sep1: str, sep2: str, sep3: str, sep4: str) -> Tuple[str, str, str, str, str]
##  def cut6u(s: str, sep1: str, sep2: str, sep3: str, sep4: str, sep5: str) -> Tuple[str, str, str, str, str, str]
##
##  def cut2_map(s: str, sep: str, map_a: Callable[[str], N1], map_b: Callable[[str], N2]) -> Tuple[N1, N2] | None
##  def cut_n_map(s: str, seps: List[str], maps: List[Callable[[str], Any] | None]) -> List[Any] | None
##
##  def char_to_digit(c: str) -> int
##  def string_to_digits(s: str) -> List[int]
##  def digits_to_int(base: int, digits: List[int]) -> int
##  def string_to_int(base: int, s: str) -> int
##
##  def digit_to_char(digit: int) -> str
##  def digits_to_string(digits: List[int]) -> str
##  def int_to_digits(base: int, n: int) -> List[int]
##  def int_to_string(base: int, n: int) -> str
##
##  def in_range(mi: int, ma: int, x: int) -> bool
##
##  def lm(f: Callable[[S1], S2], i: Iterable[S1]) -> List[S2]
##  def lf(p: Callable[[L1], bool], i: Iterable[L1]) -> List[L1]:
##  def count(p: Callable[[K1], bool], i: Iterable[K1]) -> int
##
##  Point2 = Tuple[int, int]
##  P2 = Point2
##  DIRS4
##  DIRS8
##  def iter_xy(ax: int, ay: int, bx: int, by: int) -> Iterator[Point2]
##  def iter_wh(w: int, h: int) -> Iterator[Point2]
##  def iter_neigh(dirs: List[Tuple[int, int]], x: int, y: int, minx: int | None, miny: int | None, maxx: int | None, maxy: int | None) -> Iterator[Point2]
##  def iter_neigh4(x: int, y: int, minx: int | None, miny: int | None, maxx: int | None, maxy: int | None) -> Iterator[Tuple[int, int]]
##  def iter_neigh8(x: int, y: int, minx: int | None, miny: int | None, maxx: int | None, maxy: int | None) -> Iterator[Tuple[int, int]]
##  def iter_neigh_wh(dirs: List[Tuple[int, int]], x: int, y: int, w: int, h: int) -> Iterator[Point2]
##  def iter_neigh_wh4(x: int, y: int, w: int, h: int) -> Iterator[Point2]
##  def iter_neigh_wh8(x: int, y: int, w: int, h: int) -> Iterator[Point2]
##  def get_wh(l: List[List[A]]) -> Tuple[int, int]
##
##  APLHABET
##  APLHABETU
##  DIGITS
##
##
##
##  nth (op.itemgetter)
##  ft.reduce



AOCEl = list[list[str]]
AOCInput = list[AOCEl]
AOCResult = int

ROBOTS = tuple[tuple[int, int], ...]



def parse_el(s: str) -> AOCEl:
    return lm(list, remove_last_empty(splitn(s)))

def parse(s: str) -> AOCInput:
    return lm(parse_el, splitnn(s))


def solve_robot(region: list[list[str]], visited: list[list[bool]], x: int, y: int) -> int:
    width, height = get_wh(region)

    dist = 0
    to_visit = [(x, y)]

    while True:
        next_to_visit: list[tuple[int, int]] = []

        for (x, y) in to_visit:
            if visited[y][x]:
                continue

            if region[y][x] == 'S':
                return dist

            visited[y][x] = True

            for (nx, ny) in iter_neigh_wh4(x, y, width, height):
                if region[ny][nx] != '#':
                    next_to_visit.append((nx, ny))

        dist += 1
        to_visit = next_to_visit

def solve_region_a(region: list[list[str]]) -> int:
    width, height = get_wh(region)

    visited = [[False for _ in range(width)] for _ in range(height)]

    dist = 0

    for (x, y) in iter_wh(width, height):
        if region[y][x] == '@':
            dist += solve_robot(region, visited, x, y)

    return dist

def a(inp: AOCInput) -> AOCResult:
    r = 1
    for region in inp:
        r *= solve_region_a(region)

    return r


def compute_dists(region: list[list[str]], dists: list[list[int]], x: int, y: int):
    dist = 0
    poss = [(x, y)]

    while len(poss) > 0:
        next_poss: list[tuple[int, int]] = []

        for (x, y) in poss:
            if dists[y][x] != 1000:
                continue

            dists[y][x] = dist

            for (dx, dy) in DIRS4:
                nx = x + dx
                ny = y + dy

                if region[ny][nx] != '#':
                    next_poss.append((nx, ny))

        dist += 1
        poss = next_poss

def get_min_dist(dists: list[list[int]], robots: ROBOTS) -> int:
    return max(dists[y][x] for (x, y) in robots)

def solve_region_b(region: list[list[str]]) -> int:
    # Searching state graph where one state is positions of all the robots.
    # State transitions are instructions moving all the robots at the same time.
    #
    # To search the state graph the A* algorithm is used.
    # The heuristics function is h(state) = maximum of numbers of instrucions per robot if we were to move the robots indivdiually.
    # If robot X needs 7 instructions to move to the shelter if moved individually, we know that for all the robots together we need at least 7 instructions.

    width, height = get_wh(region)

    dists = [[1000 for _ in range(width)] for _ in range(height)]

    for (x, y) in iter_wh(width, height):
        if region[y][x] == 'S':
            compute_dists(region, dists, x, y)

    nexts = [[[(x, y), (x, y), (x, y), (x, y)] for x in range(width)] for y in range(height)]

    for (x, y) in iter_wh(width, height):
        if region[y][x] == '#':
            continue

        for (di, (dx, dy)) in enumerate(DIRS4):
            nx = x + dx
            ny = y + dy

            if region[ny][nx] != '#':
                nexts[y][x][di] = (nx, ny)

    visited: set[ROBOTS] = set()

    init = tuple((x, y) for (x, y) in iter_wh(width, height) if region[y][x] == '@')
    init_min_dist = get_min_dist(dists, init)

    heap = HeHeHeap[tuple[int, ROBOTS], int](lambda a, b: a > b)
    heap.insert((0, init), init_min_dist)

    while True:
        ((dist, robots), h_dist) = heap.pop_max()

        if h_dist == dist:
            return dist

        if robots in visited:
            continue

        visited.add(robots)

        n_dist = dist + 1

        for di in range(4):
            next_robots = tuple(nexts[y][x][di] for (x, y) in robots)

            if next_robots not in visited:
                h = get_min_dist(dists, next_robots)
                heap.insert((n_dist, next_robots), n_dist + h)

def b(inp: AOCInput) -> AOCResult:
    r = 1
    for region in inp:
        r *= solve_region_b(region)

    return r



if __name__ == '__main__':
    import sys

    inp_file = 'inp.txt'

    args_len = len(sys.argv)
    if args_len >= 2:
        if sys.argv[1] == '-t':
            inp_file = 'test_inp.txt'
        elif sys.argv[1] == '-i' and args_len >= 3:
            inp_file = sys.argv[2]

    inp = parse(load_file(inp_file))
    print(a(inp))
    print(b(inp))