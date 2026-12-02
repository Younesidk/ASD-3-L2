# AGENTS.md — DSA3 site

A Starlight (Astro 7) site that presents the DSA3 tutorial series (TD) and labs (TP) in this
repository. Each series/lab is a sidebar group; each exercise is a page with the **question**
first and the **solution** (hidden until the reader clicks "Show solution") second.

## Rules

- **Bun only.** Install, run and build with Bun (`bun install`, `bun run dev`, `bun run build`,
  `bun run preview`). Never use npm, pnpm or yarn, and never leave a `package-lock.json`.
- **Never add a package.json script named `astro`.** The scripts call `bunx --bun astro …`;
  `bun --bun astro` would resolve to a script of that name and call itself forever (this once
  spawned about 100 processes).
- **Do not edit the source material.** Nothing under `../TD Exercices/` or `../TP Exercices/`, and
  not the repository's root `README.md`. The site only reads them.
- **Questions are transcribed, solutions are imported.** Copy the question wording from the subject
  PDF exactly; never paste solution code into MDX.
- **Local only.** No deployment workflow, hosting adapter, `site` or `base` option. Do not commit or
  push unless the user asks.
- The user may have their own dev server running on port 4321. Don't stop it; use another port.

## Layout

```text
site/
  astro.config.mjs                 sidebar, KaTeX (unified processor), Vite fs.allow for ../
  scripts/copy-subjects.ts         copies subject PDFs into public/subjects/ (gitignored)
  src/components/SolutionFile.astro  shows one source file from the repo, read at build time
  src/components/Solution.astro      collapsible "Show solution" wrapper
  src/content/docs/
    index.mdx                      landing page (cards to each series/lab)
    td/series-0/                   index.mdx (overview) + exercise-1.mdx … exercise-4.mdx
    tp/lab-2/, tp/lab-4/           same structure
```

## How to add a TD series or a TP lab

Example: adding **TP Lab 5**, whose files are in `../TP Exercices/TP Lab 5/` (`Lab-5.pdf`,
`Lab5-1.c`, `Lab5-2.cpp`, …). For a TD series use `td/series-N/` and `../TD Exercices/…` instead.

### 1. Read the material first

- Open the subject PDF so you see the rendered page (the Read tool shows PDF pages as images).
  `pdftotext` alone drops symbols such as ≥ ≤ ≠ ←, superscripts, and fractions.
- Read every solution file and work out which function answers which sub-question. Take the
  function names from the file, not from the question.
- If the lab folder is empty or missing (e.g. `TP Lab 3`, an empty gitlink), do not add it, and
  do not invent questions or solutions from the README.

### 2. Copy the PDF

Add one line to `subjects` in `scripts/copy-subjects.ts` (use a URL-safe file name):

```ts
'TP Exercices/TP Lab 5/Lab-5.pdf': 'tp-lab-5.pdf',
```

### 3. Create the overview page — `src/content/docs/tp/lab-5/index.mdx`

```mdx
---
title: Lab 5 — <title exactly as on the subject sheet>
description: <one line>
sidebar:
  label: Overview
  order: 0
---

<One or two sentences on the topic.>

<a href="/subjects/tp-lab-5.pdf" download="Lab-5.pdf">Download the subject (PDF)</a>

## Exercises

1. [Exercise 1 — <short name>](/tp/lab-5/exercise-1/) (`Lab5-1.c`): <one-line description>.
2. [Exercise 2 — <short name>](/tp/lab-5/exercise-2/) (`Lab5-2.cpp`): <one-line description>.
```

Use the descriptions from the root `README.md` table for that lab when there is one.

### 4. Create one page per exercise — `src/content/docs/tp/lab-5/exercise-N.mdx`

```mdx
---
title: Exercise 1 — <short name>
description: <one line>
sidebar:
  order: 1
---

import SolutionFile from '../../../../components/SolutionFile.astro';
import Solution from '../../../../components/Solution.astro';

## Question

<Statement copied from the PDF. Keep the professor's wording, numbering and bold words.
Sub-questions are a numbered list.>

1. Write a function **Foo** to …
2. Write a procedure **Bar** to …

## Solution

<Solution>

<SolutionFile file="TP Exercices/TP Lab 5/Lab5-1.c" />

| Sub-question | Function in `Lab5-1.c` |
| :--- | :--- |
| 1 | `int Foo(Node *H)` |
| 2 | `void Bar(Stack *S)` |

</Solution>
```

- `sidebar.order` is the exercise number (the overview is 0), so the sidebar stays in order.
- `<SolutionFile file="…" />` takes the path **from the repository root**, spaces included. The
  language comes from the extension (`.c` → C, `.cpp`/`.hpp` → C++) and the title is the file name.
  To show several files (e.g. a helper library), add several `<SolutionFile>`s.
- Everything between `<Solution>` and `</Solution>` is hidden until the reader clicks. Keep a blank
  line after `<Solution>` and before `</Solution>`, or the Markdown inside won't be parsed.
  Don't put headings inside `<Solution>` (they show in "On this page" but point at hidden
  content); use a **bold** line instead.
- Add the mapping table only when one file answers several sub-questions. Don't add explanations or
  complexity analysis that aren't in the repo; short connecting sentences are fine.

### 5. Register it in two places

`astro.config.mjs`, inside the matching top-level group (`TD (Tutorials)` or `TP (Labs)`):

```js
{ label: 'Lab 5 — <short title>', items: [{ autogenerate: { directory: 'tp/lab-5' } }] },
```

`src/content/docs/index.mdx`, a card in the matching `<CardGrid>`:

```mdx
<LinkCard
	title="Lab 5 — <title>"
	description="<topic>. N exercises."
	href="/tp/lab-5/"
/>
```

### 6. Check it

```sh
bun run build      # must finish; the only expected warning is the sitemap one (no `site` URL)
bun run preview    # then open the new overview and every new exercise page
```

Confirm that the sidebar order is right, that each code block is highlighted and matches the
source file, that the PDF link downloads, and that the question matches the PDF symbol for symbol.

## MDX gotchas

- **Curly braces are JavaScript in MDX.** `{1, 2, 3}` in text renders as `3`. Write `\{1, 2, 3\}`.
  (Braces inside `$…$` math and inside code blocks are fine.)
- **Math:** inline `$x_{n+1}$`, display `$$ … $$`. It is rendered by remark-math + rehype-katex
  through `markdown.processor: unified(…)` (Astro 7 deprecated `markdown.remarkPlugins`).
  `katex` is pinned to the 0.16 line to match the version rehype-katex renders with; a newer
  stylesheet breaks subscripts.
- **Pseudocode** goes in a ```` ```text ```` block, one statement per line, with ← and ≠ restored.
- Literal `<` in text can also be read as JSX; put code-like text in backticks.

## Running the dev server as an agent

`astro dev --background` does not work under Bun on Windows ("Dev server process exited before
becoming ready"). Run `bun run dev --port 4330` as a background task instead, and stop that task
when you are done.

## Documentation

- Starlight: https://starlight.astro.build (configuration, frontmatter, components)
- Astro: https://docs.astro.build (content collections, Markdown processors)
- Astro with Bun: https://docs.astro.build/en/recipes/bun/
