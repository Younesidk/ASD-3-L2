# DSA3 — TD & TP site

A [Starlight](https://starlight.astro.build) site that presents every TD series and TP lab in this
repository: one page per exercise, with the question first and the solution code second.

The solution code is read at build time from the original files in `../TD Exercices/` and
`../TP Exercices/`, so the site always shows their current contents.

## Commands (run inside `site/`)

| Command | Action |
| :--- | :--- |
| `bun install` | Install dependencies |
| `bun run dev` | Copy the subject PDFs, then start the dev server at `http://localhost:4321` |
| `bun run build` | Copy the subject PDFs, then build the site into `dist/` |
| `bun run preview` | Serve the built `dist/` locally |

`bun run subjects` (called by `dev` and `build`) copies the subject PDFs into `public/subjects/`,
which is gitignored.

## Adding a series or lab

1. Create a folder under `src/content/docs/td/` or `src/content/docs/tp/` with an `index.mdx`
   overview (`sidebar.order: 0`) and one `exercise-N.mdx` per exercise (`sidebar.order: N`).
2. Put each solution inside `<Solution>…</Solution>` (hidden until "Show solution" is clicked) and
   show files with `<SolutionFile file="TP Exercices/TP Lab N/file.c" />`; the path is relative to
   the repository root.
3. Add one sidebar group in `astro.config.mjs`, a card in `src/content/docs/index.mdx`, and the PDF
   in `scripts/copy-subjects.ts`.

[`AGENTS.md`](AGENTS.md) has the full step-by-step guide with page templates.
