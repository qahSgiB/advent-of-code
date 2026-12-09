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



AOCEl = List[str]
AOCInput = List[AOCEl]
AOCResult = int



OBSTRUCTED = 0b000001
CONNECTED  = 0b000100
FREE       = 0b010000

TRACE_TTP = { '|': 2, '-': 3, 'F': 5, '7': 7, 'L': 11, 'J': 13 }
TT = { '.': FREE,  }

LEFT = 0
TOP = 1
RIGHT = 2
BOTTOM = 3

DIR_CONN = [['-', 'L', 'F'], ['|', '7', 'F'], ['-', '7', 'J'], ['|', 'L', 'J']]

DIR_TO_DXY = [(-1, 0), (0, -1), (1, 0), (0, 1)]



def parse_el(s: str) -> AOCEl:
    return list(s)

def parse(s: str) -> AOCInput:
    return lm(parse_el, remove_last_empty(split(s, '\n')))


def dir_connected(n: str, dir: int) -> bool:
    return n in DIR_CONN[dir]

def next_dir(n: str, came_from: int) -> int:
    if n == 'L':
        return TOP if came_from == LEFT else RIGHT
    elif n == '-':
        return LEFT if came_from == LEFT else RIGHT
    elif n == 'F':
        return BOTTOM if came_from == LEFT else RIGHT
    elif n == '7':
        return LEFT if came_from == TOP else BOTTOM
    elif n == '|':
        return TOP if came_from == TOP else BOTTOM
    elif n == 'J':
        return TOP if came_from == RIGHT else LEFT
    else:
        assert False

def fill(board: list[list[str]], conn: dict[tuple[int, int], int]) -> bool:
    width = len(board[0])
    height = len(board[1])
    
    did_change = True
    any_change = False

    while did_change:
        did_change = False

        for (x, y) in iter_wh(width, height):
            if board[y][x] != '.':
                continue

            nl = OBSTRUCTED
            nr = OBSTRUCTED
            nt = OBSTRUCTED
            nb = OBSTRUCTED

            conn_d = conn.get((x, y))

            if x > 0 and conn_d != LEFT:
                n = board[y][x - 1]
                nl = CONNECTED if dir_connected(n, LEFT) else (FREE if n == '.' else OBSTRUCTED)

            if x < width - 1 and conn_d != RIGHT:
                n = board[y][x + 1]
                nr = CONNECTED if dir_connected(n, RIGHT) else (FREE if n == '.' else OBSTRUCTED)

            if y > 0 and conn_d != TOP:
                n = board[y - 1][x]
                nt = CONNECTED if dir_connected(n, TOP) else (FREE if n == '.' else OBSTRUCTED)

            if y < height - 1 and conn_d != BOTTOM:
                n = board[y + 1][x]
                nb = CONNECTED if dir_connected(n, BOTTOM) else (FREE if n == '.' else OBSTRUCTED)

            connected_count = ((nl + nr + nt + nb) >> 2) & 0b11
            obstructed_count = (nl + nr + nt + nb) & 0b11

            if connected_count >= 2:
                if nl == CONNECTED:
                    if nt == CONNECTED:
                        board[y][x] = 'J'
                    elif nr == CONNECTED:
                        board[y][x] = '-'
                    else:
                        board[y][x] = '7'
                elif nt == CONNECTED:
                    if nr == CONNECTED:
                        board[y][x] = 'L'
                    else:
                        board[y][x] = '|'
                else:
                    board[y][x] = 'F'

                did_change = True
            elif obstructed_count >= 2:
                if nl == OBSTRUCTED:
                    if nt == OBSTRUCTED:
                        board[y][x] = 'F'
                    elif nr == OBSTRUCTED:
                        board[y][x] = '|'
                    else:
                        board[y][x] = 'L'
                elif nt == OBSTRUCTED:
                    if nr == OBSTRUCTED:
                        board[y][x] = '7'
                    else:
                        board[y][x] = '-'
                else:
                    board[y][x] = 'J'

                did_change = True

        if did_change:
            any_change = True

    return any_change

def find_next_from_empty(board: list[list[str]], x: int, y: int) -> int | None:
    width = len(board[0])
    height = len(board)

    if x > 0:
        nl = board[y][x - 1]
        if dir_connected(nl, LEFT):
            return LEFT
    if x < width - 1:
        nr = board[y][x + 1]
        if dir_connected(nr, RIGHT):
            return RIGHT
    if y > 0:
        nl = board[y - 1][x]
        if dir_connected(nl, TOP):
            return TOP
    if y < height - 1:
        nl = board[y + 1][x]
        if dir_connected(nl, BOTTOM):
            return BOTTOM

    return None

def find_conn(board: list[list[str]], x: int, y: int) -> tuple[int, int] | None:
    dir_ = find_next_from_empty(board, x, y)
    if dir_ is None:
        return None

    (dx, dy) = DIR_TO_DXY[dir_]
    x += dx
    y += dy

    while True:
        n = inp[y][x]
        if n == '.':
            break

        dir_ = next_dir(n, dir_)
        (dx, dy) = DIR_TO_DXY[dir_]
        x += dx
        y += dy

    return (x, y)

def get_conn(board: list[list[str]]) -> dict[tuple[int, int], int]:
    conn: dict[tuple[int, int], int] = {}

    width = len(board[0])
    height = len(board)

    for (x, y) in iter_wh(width, height):
        if inp[y][x] != '.':
            continue

        if (x, y) in conn:
            continue

        c = find_conn(board, x, y)
        if c is None:
            continue

        (cx, cy) = c
        dx = cx - x
        dy = cy - y

        if abs(dx) + abs(dy) != 1:
            continue

        if dx == -1:
            d = LEFT
            rd = RIGHT
        elif dy == -1:
            d = TOP
            rd = BOTTOM
        elif dx == 1:
            d = RIGHT
            rd = LEFT
        else:
            d = BOTTOM
            rd = TOP

        conn[(x, y)] = d
        conn[(cx, cy)] = rd

    return conn

def get_ttp(board: list[list[str]]) -> int:
    width = len(inp[0])
    height = len(inp[1])

    ttp = 0
    
    for (x, y) in iter_wh(width, height):
        t = inp[y][x]
        if t != '.' and t != '#':
            ttp += (y + 1 + x * 1000) * TRACE_TTP[t]

    return ttp

def print_board(board: list[list[str]]):
    for line in board:
        print(''.join(line))


def a(inp: AOCInput) -> AOCResult:
    fill(inp, {})
    return get_ttp(inp)

def b(inp: AOCInput) -> AOCResult:
    fill(inp, {})

    did_change = True

    while did_change:
        conn = get_conn(inp)
        did_change = fill(inp, conn)

    print_board(inp)

    return get_ttp(inp)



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
