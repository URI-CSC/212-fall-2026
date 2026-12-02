# Demos

Interactive demos for CSC 212. Each demo is a single HTML file: download it, then open it in your web browser. You do not need to install anything, and the demos work without an internet connection. Each demo has a **How to use this demo** section at the top of the page.

| File | What it shows |
|---|---|
| `recursive-helpers.html` | Step-by-step trace of recursive helpers that return a pointer: list `remove_r`, BST `insert_helper`, and BST `remove_helper` |
| `balanced-trees.html` | Step-by-step insert into a left-leaning red-black tree, shown next to its 2-3 tree: each rotation and color flip, and what it means in the 2-3 tree |
| `hash-chaining.html` | Step-by-step insert, search, and remove in a hash table with separate chaining (lecture 17): the hash value, the bucket, and each compare. Compare hash functions, resize as in lecture 18, and try hash flooding |
| `hash-open-addressing.html` | Step-by-step insert, search, and remove with linear probing, quadratic probing, or double hashing (lecture 18): each probe, clusters, and tombstones. Resize, compare probe counts with the formulas, and try hash flooding |

## Option 1: download one file from GitHub

1. On GitHub, open the `demos` folder and click the file name, for example `recursive-helpers.html`.
2. GitHub shows the **source code** of the page, not the demo. This is expected.
3. Click the **Download raw file** button (the down-arrow icon at the top right of the code).
4. Find the file in your `Downloads` folder and double-click it. It opens in your default browser.

> [!WARNING]
> Do not right-click the file name and choose "Save Link As". That saves the GitHub page around the file, not the demo itself.

If the file does not open in a browser, check its name:

- it must end in `.html`, not `.html.txt` or `.txt`
- on Windows, turn on file extensions to see the full name: in File Explorer, choose **View > Show > File name extensions**
- you can also drag the file onto an open browser window

## Option 2: use your clone of the course repository

If you already cloned the repository, get the latest files and open the demo from the terminal.

```
$ cd 212-fall-2026
$ git pull
```

Then open the file:

- macOS: `$ open demos/recursive-helpers.html`
- Windows (PowerShell): `PS> start demos\recursive-helpers.html`
- Linux: `$ xdg-open demos/recursive-helpers.html`

Or double-click the file in your file manager.


