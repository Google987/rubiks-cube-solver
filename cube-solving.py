import kociemba
import time
from detect_colors import run_cube_detection


def colors_to_faces(cube):
    """Convert a 54-character color string to Kociemba notation."""
    cube = cube.lower().replace(" ", "").replace("\n", "")

    if len(cube) != 54:
        raise ValueError(f"Cube must contain 54 colors, got {len(cube)}")

    # If using first-letter color notation:
    # y=yellow, o=orange, g=green, w=white, r=red, b=blue
    letter_to_face = {
        "y": "U",
        "o": "R",
        "g": "F",
        "w": "D",
        "r": "L",
        "b": "B",
    }

    try:
        return "".join(letter_to_face[c] for c in cube)
    except KeyError as e:
        raise ValueError(f"Invalid color character: {e.args[0]}")


def solve_the_cube(solution):
    from motor_control import close, solve_physical_cube
    solve_physical_cube(solution)
    close()


if __name__ == "__main__":

    # order: URFDLB
    # colors = "wgowyywor ygbgoboyw bggwgwyry rbgrwowyg obrorroybyrbobwrbg"

    colors = run_cube_detection()
    cube = colors_to_faces(colors)

    print("Kociemba string:", cube)
    solution = kociemba.solve(cube)
    # solution = "U2 D' R' L U2 B D L' B U' L' U2 F2 L2 F2 R2 F2 U2 F2 U' B2"
    # solution = "B2 U F2 U2 F2 R2 F2 L2 F2 U2 L U B' L D' B' U2 L' R D U2"
    print("Solution: ", solution)
    input("Place the cube properly and press Enter...")
    start_time = time.perf_counter()
    solve_the_cube(solution)
    end_time = time.perf_counter()
    elapsed_time = end_time - start_time
    print("SOLVED")
    print(f"Time taken to solve the cube: {elapsed_time:.2f} seconds")
