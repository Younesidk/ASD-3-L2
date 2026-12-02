// @ts-check
import { fileURLToPath } from 'node:url';
import { defineConfig } from 'astro/config';
import starlight from '@astrojs/starlight';
import { unified } from '@astrojs/markdown-remark';
import remarkMath from 'remark-math';
import rehypeKatex from 'rehype-katex';

// The solution files live one level above `site/` (in "TD Exercices/" and "TP Exercices/").
const repoRoot = fileURLToPath(new URL('..', import.meta.url));

// https://astro.build/config
export default defineConfig({
	markdown: {
		// Astro 7 renders Markdown with Sätteri by default; math needs the remark/rehype pipeline.
		// MDX inherits this processor.
		processor: unified({
			remarkPlugins: [remarkMath],
			rehypePlugins: [rehypeKatex],
		}),
	},
	vite: {
		server: {
			fs: {
				// Let the dev server read the original source files outside the project root.
				allow: [repoRoot],
			},
		},
	},
	integrations: [
		starlight({
			title: 'DSA3 — TD & TP',
			// The 404 page is src/content/docs/404.md, rendered by the docs route.
			disable404Route: true,
			social: [{ icon: 'github', label: 'GitHub', href: 'https://github.com/Younesidk/ASD-3-L2' }],
			customCss: ['katex/dist/katex.min.css'],
			sidebar: [
				{
					label: 'TD (Tutorials)',
					items: [
						{ label: 'Series 0 — Basics revision', items: [{ autogenerate: { directory: 'td/series-0' } }] },
					],
				},
				{
					label: 'TP (Labs)',
					items: [
						{ label: 'Lab 2 — Linked lists', items: [{ autogenerate: { directory: 'tp/lab-2' } }] },
						{ label: 'Lab 4 — Recursion', items: [{ autogenerate: { directory: 'tp/lab-4' } }] },
					],
				},
			],
		}),
	],
});
