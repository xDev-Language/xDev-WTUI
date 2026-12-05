'use strict';

const fs      = require('node:fs');
const http    = require('node:http');
const path    = require('node:path');
const site    = path.resolve(__dirname, '..');
const project = path.resolve(site, '..');
const read    = file => fs.readFileSync(path.join(project, file), 'utf8').replace(/\r\n/g, '\n');
const escape  = text =>
  String(text).replace(
    /[&<>"']/g,
    character =>
      ({
        '&': '&amp;',
        '<': '&lt;',
        '>': '&gt;',
        '"': '&quot;',
        "'": '&#39;',
      })[character],
  );
const inlineCode = text => escape(text).replace(/`([^`\n]+)`/g, '<code>$1</code>');

// Read the documentation blocks and standalone C examples.
function loadEntry(directory, filename) {
  const sourceUrl = directory + '/' + filename;
  const source    = read('docs/' + sourceUrl);
  const comment   = source.match(
    /\/\*(?:(?!\*\/)[\s\S])*?\$DOC\$((?:(?!\*\/)[\s\S])*?)\$DOCEND\$(?:(?!\*\/)[\s\S])*?\*\//,
  );

  if (!comment) throw Error(sourceUrl + ': missing documentation block $DOC$…$DOCEND$');

  const body = comment[1].replace(/^[ \t]*\*[ \t]?/gm, '');
  const sections = new Map();
  const markers = [...body.matchAll(/^[ \t]*\$([A-Z]+)\$[ \t]*$/gm)];

  for (const [index, marker] of markers.entries()) {
    sections.set(
      marker[1],
      body.slice(marker.index + marker[0].length, markers[index + 1]?.index).trim(),
    );
  }
  for (const key of ['NAME', 'ONELINER', 'SYNTAX']) {
    if (!sections.get(key)) throw Error(sourceUrl + ': missing section $' + key + '$');
  }
  const program = source.slice(comment.index + comment[0].length).trim();
  if (!sections.get('EXAMPLES') && /\bint\s+main\s*\(/.test(program)) {
    sections.set('EXAMPLES', program);
  }

  return {
    name: sections.get('NAME'),
    signature: sections.get('SYNTAX'),
    summary: sections.get('ONELINER').replace(/\s+/g, ' '),
    sections,
    url: 'reference/' + path.basename(filename, '.c'),
    sourceUrl,
  };
}

const collator = new Intl.Collator('en');

function loadEntries() {
  return [functionsCollection, ...headerCollections]
    .flatMap(collection =>
      fs
        .readdirSync(path.join(site, collection.directory), { withFileTypes: true })
        .filter(file => file.isFile() && file.name.endsWith('.c'))
        .map(file => ({ ...loadEntry(collection.directory, file.name), collection })),
    )
    .sort((left, right) => collator.compare(left.name, right.name));
}

// Page paths, collections, and shared assets.
const samples = [
  {
    title: 'Logo WTUI',
    url: 'examples/logo-wtui',
    file: 'docs/content/examples/logo-wtui.c',
    sourceUrl: 'assets/images/logo-wtui.c',
    summary: 'C source used to generate the documentation logo.',
  },
  {
    title: 'color-0xFF-1.c',
    url: 'examples/color-0xff-1',
    file: 'docs/content/examples/color-0xFF-1.c',
    sourceUrl: 'examples/color-0xFF-1.c',
    summary: 'Choose a foreground and background pair from a table of 256 color attributes.',
  },
  {
    title: 'color-0xFF-2.c',
    url: 'examples/color-0xff-2',
    file: 'docs/content/examples/color-0xFF-2.c',
    sourceUrl: 'examples/color-0xFF-2.c',
    summary: 'Display the 16 foreground colors on each background with their color names.',
  },
  {
    title: 'color-0xFF-3.c',
    url: 'examples/color-0xff-3',
    file: 'docs/content/examples/color-0xFF-3.c',
    sourceUrl: 'examples/color-0xFF-3.c',
    summary: 'Inspect the RGB values of the 16 terminal palette entries and preview their color combinations.',
  },
  {
    title: 'viewer.c',
    url: 'examples/viewer',
    file: 'docs/content/examples/viewer.c',
    sourceUrl: 'examples/viewer.c',
    summary: 'Browse a text file in the terminal with the keyboard and mouse.',
  },
].sort((left, right) => collator.compare(path.posix.basename(left.file), path.posix.basename(right.file)));
const typesUrl      = 'reference/types';
const typesTitle    = 'Types';
const referenceUrl  = 'reference/index';
const functionsCollection = { url: referenceUrl, title: 'Functions', directory: 'content/functions' };
const terminalUrl   = 'reference/terminal';
const terminalTitle = 'General Terminal';
const itemUrl       = 'reference/items';
const itemTitle     = 'Item';
const graphicsUrl       = 'reference/graphics';
const graphicsTitle     = 'Lightweight Graphics';
const classesHeader     = 'include/xdev-wtui-classes.h';
const headerCollections = [
  {
    url: terminalUrl,
    title: terminalTitle,
    directory: 'content/terminal',
    lead: 'Support for window and desktop settings depends on the active terminal driver.',
  },
  {
    url: itemUrl,
    title: itemTitle,
    directory: 'content/items',
    lead: 'An ITEM holds a value such as a string, number, date, or array. Use these functions to check its type, read or change its value, and work with array elements.',
  },
  { url: graphicsUrl, title: graphicsTitle, directory: 'content/graphics' },
  {
    url: 'reference/tbcolumn',
    title: 'TBColumn',
    section: 'TBColumn',
    header: classesHeader,
    source: 'src/xdev-wtui-tbcolumn.c',
    directory: 'content/tbcolumn',
    lead: 'Define a data column for a TBrowse display. Each column has a callback that returns the value for the current row.',
  },
  {
    url: 'reference/tbrowse',
    title: 'TBrowse',
    header: classesHeader,
    source: 'src/xdev-wtui-tbrowse.c',
    directory: 'content/tbrowse',
    lead: 'Display and navigate a table of data in a terminal. The application supplies callbacks to move the data source.',
  },
  {
    url: 'reference/get',
    title: 'Get',
    header: classesHeader,
    source: 'src/xdev-wtui-get.c',
    directory: 'content/get',
    lead: 'Edit one variable of type C, D, L or N in a field of the terminal, with a picture, a caption and WHEN and VALID callbacks.',
  },
  {
    url: 'reference/menuitem',
    title: 'MenuItem',
    header: classesHeader,
    source: 'src/xdev-wtui-menuitem.c',
    directory: 'content/menuitem',
    lead: 'Create a menu item that calls a block, opens a submenu, or separates groups of items.',
  },
  {
    url: 'reference/popupmenu',
    title: 'PopUpMenu',
    header: classesHeader,
    source: 'src/xdev-wtui-popupmenu.c',
    directory: 'content/popupmenu',
    lead: 'Build and display a terminal pop-up menu with selectable items, separators, and submenus.',
  },
  {
    url: 'reference/topbarmenu',
    title: 'TopBarMenu',
    header: classesHeader,
    source: 'src/xdev-wtui-topbarmenu.c',
    directory: 'content/topbarmenu',
    lead: 'Build the main menu of a terminal application from items that call a function or open pop-up menus.',
  },
  {
    url: 'reference/checkbox',
    title: 'CheckBox',
    header: classesHeader,
    source: 'src/xdev-wtui-checkbox.c',
    directory: 'content/checkbox',
    lead: 'Display a two-state terminal control with a caption and callbacks for focus and checked-state changes.',
  },
  {
    url: 'reference/pushbutton',
    title: 'PushButton',
    header: classesHeader,
    source: 'src/xdev-wtui-pushbutton.c',
    directory: 'content/pushbutton',
    lead: 'Display a terminal button and run a callback when it is activated.',
  },
  {
    url: 'reference/radiobutto',
    title: 'RadioButto',
    header: classesHeader,
    source: 'src/xdev-wtui-radiobutto.c',
    directory: 'content/radiobutto',
    lead: 'Draw a radio button with a caption and accelerator, and use it in a group of mutually exclusive choices.',
  },
  {
    url: 'reference/radiogroup',
    title: 'RadioGroup',
    header: classesHeader,
    source: 'src/xdev-wtui-radiogroup.c',
    directory: 'content/radiogroup',
    lead: 'Group radio buttons into mutually exclusive choices and manage their selection and focus.',
  },
  {
    url: 'reference/scrollbar',
    title: 'ScrollBar',
    header: classesHeader,
    source: 'src/xdev-wtui-scrollbar.c',
    directory: 'content/scrollbar',
    lead: 'Draw a vertical or horizontal scroll bar, position its thumb, and identify clicks on its parts.',
  },
  {
    url: 'reference/listbox',
    title: 'ListBox',
    header: classesHeader,
    source: 'src/xdev-wtui-listbox.c',
    directory: 'content/listbox',
    lead: 'Present selectable items in an always-open or drop-down list with an optional vertical scroll bar.',
  },
  {
    url: 'reference/buttonbar',
    title: 'ButtonBar',
    header: classesHeader,
    source: 'src/xdev-wtui-buttonbar.c',
    methodSections: ['items', 'display', 'the keys and the mouse'],
    directory: 'content/buttonbar',
    lead: 'Display actions on the last terminal row and activate them with the mouse or shortcut keys.',
  },
  {
    url: 'reference/sidebar',
    title: 'Sidebar',
    header: classesHeader,
    source: 'src/xdev-wtui-sidebar.c',
    directory: 'content/sidebar',
    lead: 'Display a menu along the side of the terminal with groups that expand in place.',
  },
  {
    url: 'reference/error',
    title: 'Error',
    header: classesHeader,
    source: 'src/xdev-wtui-error.c',
    directory: 'content/error',
    lead: 'Describe a runtime error: what failed, in which subsystem, how severe it is and how the program can recover.',
  },
];
const legacyHeaderCollections = [
  {
    url: 'reference/getsys',
    title: 'GetSys',
    header: classesHeader,
    source: 'src/xdev-wtui-getsys.c',
    lead: 'Run a READ: edit a list of Get objects with the keyboard and the mouse.',
  },
  {
    url: 'reference/menusys',
    title: 'MenuSys',
    header: classesHeader,
    source: 'src/xdev-wtui-menusys.c',
    lead: 'Run a top bar menu, dispatch item shortcuts, and connect the menu to a READ.',
  },
];
const referenceNavigation = [...headerCollections, { url: typesUrl, title: typesTitle }].sort(
  (left, right) => collator.compare(left.title, right.title),
);
const buildUrl    = 'reference/build/index';
const buildTitle  = 'Building';
const examplesUrl = 'examples/index';
const logo        = 'assets/images/logo-wtui.svg';
const interFont   = 'assets/fonts/InterVariable.woff2';
const projectName = 'xDev-WTUI';
const siteTitle   = projectName + ' Documentation';

// Render the common layout and individual pages.
function page(file, title, content, options = {}) {
  const base = '../'.repeat(file.split('/').length - 1);
  const active = options.active ?? file;
  const sidebarLink = (url, text) => {
    const selected = active === url;
    return (
      '<a class="sidebar-link' +
      (selected ? ' active' : '') +
      '" href="' +
      base +
      url +
      '"' +
      (selected ? ' aria-current="page"' : '') +
      '>' +
      escape(text) +
      '</a>'
    );
  };
  return `<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta name="description" content="${escape(options.description ?? (title === siteTitle ? 'Documentation for the xDev-WTUI library for text user interfaces.' : title + ' in the xDev-WTUI documentation.'))}">
  <meta name="color-scheme" content="light">
  <title>${title === siteTitle ? siteTitle : escape(title) + ' · ' + siteTitle}</title>
  <link rel="icon" href="${base + logo}" type="image/svg+xml">
  <link rel="preload" href="${base + interFont}" as="font" type="font/woff2" crossorigin>
  <link rel="stylesheet" href="${base}assets/css/site.css">
  <script src="${base}assets/js/syntax.js" defer></script>
  <script src="${base}assets/js/site.js" defer></script>
</head>
<body data-base="${base}"${file.startsWith('reference/') ? ' class="api-reference"' : ''}>
  <a class="skip-link" href="#main-content">Skip to content</a>
  <header class="site-header">
    <button class="menu-button" type="button" aria-label="Open navigation" aria-controls="site-navigation" aria-expanded="false">☰</button>
    <div class="header-actions">
      <button class="search-trigger" type="button" aria-label="Search documentation" aria-haspopup="dialog">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" aria-hidden="true"><circle cx="10.5" cy="10.5" r="6.5"/><path d="m16 16 4 4"/></svg>
        <span>Search documentation</span><kbd>Ctrl+K</kbd>
      </button>
      <a class="github-link" href="https://github.com/xDev-Language/xDev-WTUI" aria-label="xDev-WTUI on GitHub">
        <svg viewBox="0 0 24 24" fill="currentColor" aria-hidden="true"><path d="M12 .9A11.1 11.1 0 0 0 8.5 22.5c.6.1.8-.2.8-.5v-2c-3.4.7-4.1-1.4-4.1-1.4-.6-1.4-1.4-1.8-1.4-1.8-1.1-.7.1-.7.1-.7 1.2.1 1.8 1.2 1.8 1.2 1.1 1.8 2.8 1.3 3.6 1 .1-.8.4-1.3.8-1.6-2.7-.3-5.6-1.4-5.6-6.1 0-1.3.5-2.4 1.2-3.3-.1-.3-.5-1.6.2-3.3 0 0 1-.3 3.4 1.3a11.8 11.8 0 0 1 6.2 0C18 3.7 19 4 19 4c.7 1.7.3 3 .2 3.3.8.9 1.2 2 1.2 3.3 0 4.7-2.9 5.8-5.6 6.1.4.4.8 1.1.8 2.2V22c0 .3.2.6.8.5A11.1 11.1 0 0 0 12 .9Z"/></svg>
      </a>
    </div>
  </header>
  <div class="site-layout">
    <aside class="sidebar" id="site-navigation">
      <div class="sidebar-top"><button class="close-menu" type="button" aria-label="Close navigation">×</button></div>
      <nav aria-label="Table of contents">
        ${sidebarLink('index', 'Home')}
        ${sidebarLink(referenceUrl, functionsCollection.title)}
        <div class="sidebar-collection">
          ${referenceNavigation.map(({ url, title }) => sidebarLink(url, title)).join('\n          ')}
        </div>
        <div class="sidebar-collection">${sidebarLink(examplesUrl, 'Examples')}</div>
        <div class="sidebar-collection">${sidebarLink(buildUrl, buildTitle)}</div>
      </nav>
    </aside>
    <main id="main-content" class="main-content${options.overview ? ' overview' : ''}" tabindex="-1">
      ${content}
      <footer class="site-footer">
        <span>Copyright © 2024-2026 xDev-Language</span>
        <span>Created by the xDev community.</span>
      </footer>
    </main>
  </div>
  <div class="menu-backdrop" hidden></div>
  <dialog class="search-dialog" aria-labelledby="search-label">
    <div class="search-input-row">
      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" aria-hidden="true"><circle cx="10.5" cy="10.5" r="6.5"/><path d="m16 16 4 4"/></svg>
      <label class="sr-only" for="doc-search" id="search-label">Search documentation</label>
      <input id="doc-search" type="search" placeholder="Function name or part of a description…" autocomplete="off" spellcheck="false" autofocus>
      <button class="close-search" type="button" aria-label="Close search">Esc</button>
    </div>
    <p class="search-status" role="status" aria-live="polite"></p>
    <div class="search-results" id="search-results"></div>
  </dialog>
  <div class="toast" role="status" aria-live="polite"></div>
</body>
</html>
`;
}

function heading(title, lead = '') {
  return (
    '<header class="page-heading"><h1>' +
    escape(title) +
    '</h1>' +
    (lead ? '<p>' + escape(lead) + '</p>' : '') +
    '</header>'
  );
}

function codeBlock(code, title, id, language = 'c') {
  return `<div class="code-block">
    <div class="code-toolbar">${title ? `<span>${escape(title)}</span>` : ''}
      <button type="button" class="copy-button" data-copy="${id}" aria-label="Copy code" title="Copy code">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" aria-hidden="true"><rect x="8" y="8" width="12" height="12" rx="2"/><path d="M16 8V6a2 2 0 0 0-2-2H6a2 2 0 0 0-2 2v8a2 2 0 0 0 2 2h2"/></svg>
      </button>
    </div>
    <pre tabindex="0"><code id="${id}" class="language-${language}">${escape(code)}</code></pre>
  </div>`;
}

function entryRow(url, name, summary) {
  return `<a class="entry-row" href="${escape(url)}"><div><h3>${escape(name)}</h3><p>${escape(summary)}</p></div></a>`;
}

function functionRows(entries) {
  return entries
    .map(entry => entryRow(path.posix.basename(entry.url), entry.name, entry.summary))
    .join('\n');
}

function catalog(entries) {
  const { url, title } = functionsCollection;
  const functions = entries.filter(entry => entry.collection === functionsCollection);
  const byLetter = Map.groupBy(functions, entry => entry.name[0].toUpperCase());
  const alphabet = [...byLetter.keys()]
    .map(letter => '<a href="#letter-' + letter + '">' + letter + '</a>')
    .join('');
  const sections = [...byLetter]
    .map(
      ([letter, functions]) => `<section id="letter-${letter}" class="letter-group">
    <h2>${letter}</h2>
    <div>${functionRows(functions)}</div>
  </section>`,
    )
    .join('\n');
  return page(
    url,
    title,
    heading(title) +
      '<nav class="alphabet" aria-label="Jump to letter">' +
      alphabet +
      '</nav>' +
      sections,
  );
}

function headerDeclarations(collection) {
  const { header = 'include/xdev-wtui.h', section: title = collection.title } = collection;
  const section = read(header)
    .split(/^\/\* -+/m)
    .find(block => block.split('\n').some(line => line.trim() === title));
  if (!section) throw Error(header + ' is missing the ' + title + ' section.');

  return [
    ...section.matchAll(/^[ \t]*([A-Za-z_][\w \t*]*?\b([A-Za-z_]\w*)\([^;\n]*\);)[ \t]*$/gm),
  ].map(([, declaration, name]) => ({ name, signature: declaration.trim().replace(/\s+/g, ' ') }));
}

function signatureList(declarations, cards) {
  const rows         = declarations
    .map(({ name, signature }) => {
      const entry = cards.get(name);
      const row = entry
        ? entryRow(path.posix.basename(entry.url), entry.name, entry.summary)
        : `<span class="entry-row"><code>${escape(signature)}</code></span>`;
      return `<li id="${name.toLowerCase()}">${row}</li>`;
    })
    .join('\n');
  return '<ul class="signature-list" role="list">' + rows + '</ul>';
}

function classSections(collection, declarations, cards) {
  const remaining = new Map(declarations.map(declaration => [declaration.name, declaration]));
  const sections = [];
  const methods = [];

  for (const block of read(collection.source).split(/^\/\* -+/m)) {
    const [, label] = block.match(/^\n[ \t]+\w+: ([^;\n]+)/) ?? [];
    if (!label) continue;

    const functions = [];
    for (const [, name] of block.matchAll(/^[A-Za-z_][\w \t*]*?\b([A-Za-z_]\w*)\([^;\n]*\)[ \t]*\n\{/gm)) {
      if (remaining.has(name)) {
        functions.push(remaining.get(name));
        remaining.delete(name);
      }
    }

    if (collection.methodSections?.includes(label)) {
      methods.push(...functions);
    } else if (functions.length) {
      const title = label[0].toUpperCase() + label.slice(1);
      if (title === 'Creating and freeing') {
        functions.sort((left, right) =>
          Number(left.name.endsWith('Free')) - Number(right.name.endsWith('Free')),
        );
      }
      sections.push([title, functions]);
    }
  }

  if (methods.length) sections.push(['Methods', methods.sort((a, b) => a.name.localeCompare(b.name))]);
  if (remaining.size) sections.push(['Other functions', [...remaining.values()]]);
  const sectionTitles = new Map([
    ['Creating and freeing', ''],
    ['Instance variables', 'Instance variables functions'],
    ['Methods', 'Functions (method-like)'],
  ]);
  return sections.map(([title, functions]) => {
    const id = title.toLowerCase().replace(/ /g, '-');
    const headingText = sectionTitles.get(title) ?? title;
    const heading = headingText ? `<h2>${escape(headingText)}</h2>` : '';
    return `<section class="doc-section" id="${escape(id)}">${heading}${signatureList(functions, cards)}</section>`;
  }).join('');
}

function headerCollectionPage(collection, entries) {
  const cards = new Map(entries.map(entry => [entry.name, entry]));
  const declarations = headerDeclarations(collection);
  const content = collection.source
    ? classSections(collection, declarations, cards)
    : signatureList(declarations, cards);
  return page(
    collection.url,
    collection.title,
    heading(collection.title, collection.lead) + content,
  );
}

function navigation(previous, next) {
  const item = (peer, direction, label) =>
    peer
      ? `<a class="entry-nav-button" rel="${direction}" href="${path.posix.basename(peer.url)}" title="${escape(peer.name ?? peer.title)}">${label}</a>`
      : `<button class="entry-nav-button" type="button" disabled>${label}</button>`;
  return (
    '<nav class="entry-navigation" aria-label="Navigate between entries">' +
    item(previous, 'prev', 'Previous entry') +
    item(next, 'next', 'Next entry') +
    '</nav>'
  );
}

function entryHeading(title, summary, collection, collectionUrl, previous, next) {
  return `<header class="page-heading doc-heading">
    <div class="doc-heading-copy">
      <a class="eyebrow" href="${collectionUrl}">${escape(collection)}</a>
      <h1>${escape(title)}</h1>
      <p>${escape(summary)}</p>
    </div>
    ${navigation(previous, next)}
  </header>`;
}

function paragraphs(value) {
  return value
    .trim()
    .split(/\n\s*\n/)
    .filter(Boolean)
    .map(paragraph => '<p>' + escape(paragraph) + '</p>')
    .join('');
}

function renderInstance(value) {
  if (!value) return '';

  const [type, ...descriptions] = value.split('\n');
  return `<h3 class="instance-type"><code>${escape(type)}</code></h3>${renderArguments(descriptions.join('\n'))}`;
}

function renderArguments(value, instanceFields = '') {
  const introduction = [];
  const args = [];

  for (const line of value.split('\n')) {
    const quoted = line.match(/^\s*`([^`]+)`\s*(.*)$/);
    const bare = line.match(/^\s*([A-Za-z_]\w*)\s*$/);
    if (quoted || bare) {
      args.push({ name: (quoted || bare)[1], description: [quoted?.[2] ?? ''] });
    } else {
      (args.at(-1)?.description ?? introduction).push(line);
    }
  }

  if (!args.length) return paragraphs(value);
  const instanceIndex = instanceFields ? args.findIndex(arg => arg.name === 'instance') : -1;
  const intro = paragraphs(introduction.join('\n'));
  if (instanceIndex < 0) return intro + argumentList(args);
  return intro + argumentList(args.slice(0, instanceIndex)) + instanceFields + argumentList(args.slice(instanceIndex + 1));
}

function argumentList(args) {
  if (!args.length) return '';
  const items = args.map(({ name, description }) => {
    const [first, ...rest] = description
      .join('\n')
      .trim()
      .replace(/^[-–—](?:\s+|$)/, '')
      .split(/\n\s*\n/);
    const text = first
      ? `<span class="argument-dash" aria-hidden="true">-</span><div><p>${inlineCode(first)}</p>${paragraphs(rest.join('\n\n'))}</div>`
      : '';
    return `<div class="argument-item">
      <dt class="argument-name"><code>${escape(name)}</code></dt>
      <dd class="argument-description">${text}</dd>
    </div>`;
  });
  return '<dl class="argument-list">' + items.join('') + '</dl>';
}

function entryDetails(entry, peers) {
  const labels = [
    ['ARGUMENTS', 'Arguments'],
    ['RETURNS', 'Return value'],
    ['DESCRIPTION', 'Description'],
    ['NOTES', 'Notes'],
    ['EXAMPLES', 'Example'],
    ['OUTPUT', 'Output'],
    ['SEEALSO', 'See also'],
  ];
  return labels
    .map(([key, label]) => {
      const value = entry.sections.get(key);
      if (!value) return '';
      let body;
      if (key === 'ARGUMENTS') {
        const instance = /\b\w+Instance\s+\*\s*instance\b/.test(entry.signature)
          ? peers.find(peer => peer.collection === entry.collection && peer.sections.has('INSTANCE'))
              ?.sections.get('INSTANCE')
          : undefined;
        body = renderArguments(value, renderInstance(instance));
      } else if (key === 'EXAMPLES') {
        body = codeBlock(value, path.posix.basename(entry.sourceUrl), 'code-function-example');
      } else if (key === 'OUTPUT') {
        body =
          '<div class="code-block output-block"><pre tabindex="0"><code id="code-output">' +
          escape(value) +
          '</code></pre></div>';
      } else if (key === 'SEEALSO') {
        const links = value.split(',').map(name => {
          const label = name.trim();
          const target = peers.find(peer => peer.name === label);
          return target
            ? '<a href="' + escape(path.posix.basename(target.url)) + '">' + escape(label) + '</a>'
            : '<span class="unlinked-reference">' + escape(label) + '</span>';
        });
        body = '<div class="related-links">' + links.join('') + '</div>';
      } else {
        body = paragraphs(value);
      }
      return (
        '<section class="doc-section" id="' +
        key.toLowerCase() +
        '"><h2>' +
        label +
        '</h2>' +
        body +
        '</section>'
      );
    })
    .join('');
}

function overview() {
  return page(
    'index',
    siteTitle,
    read('docs/content/overview/index.html'),
    { overview: true },
  );
}

function renderEntry(entry, entries) {
  const peers = entries.filter(candidate => candidate.collection === entry.collection);
  const index = peers.indexOf(entry);
  const { title: collectionTitle, url: collectionUrl } = entry.collection;
  return page(
    entry.url,
    entry.name,
    entryHeading(
      entry.name,
      entry.summary,
      collectionTitle,
      path.posix.basename(collectionUrl),
      peers[index - 1],
      peers[index + 1],
    ) +
      '<section class="doc-section" id="syntax"><h2>Syntax</h2>' +
      codeBlock(entry.signature, null, 'code-syntax') +
      '</section>' +
      entryDetails(entry, entries),
    { active: collectionUrl, description: entry.summary },
  );
}

function typesPage() {
  const header = read('include/xdev-wtui.h');
  const boolStart = header.indexOf('#ifndef XBOOL_DEFINED');
  const boolType = header.slice(boolStart, header.indexOf('/* ---', boolStart)).trim();
  const constants = header
    .split('\n')
    .filter(line =>
      /^#define\s+(?:NIL\b|IIF\b|UNUSED\b|MAX\b|MIN\b|Array\b|CLR_|SC_|IT_)/.test(line),
    )
    .join('\n');
  return page(
    typesUrl,
    typesTitle,
    heading(typesTitle, 'Common declarations used by the functions in this reference.') +
      '<section class="doc-section"><h2>Boolean type</h2>' +
      codeBlock(boolType, 'xdev-wtui.h', 'code-types') +
      '</section>' +
      read('docs/content/types/values-and-arrays.html') +
      '<section class="doc-section"><h2>Constants and macros</h2>' +
      codeBlock(constants, 'xdev-wtui.h', 'code-macros') +
      '</section>',
  );
}

function buildTable(block) {
  const [header, divider, ...rows] = block.split('\n');
  const cells = line =>
    line
      .trim()
      .slice(1, -1)
      .split('|')
      .map(cell => cell.trim());
  const alignment = cells(divider).map(marker => {
    if (!marker.endsWith(':')) return '';
    return marker.startsWith(':') ? ' class="align-center"' : ' class="align-right"';
  });
  const row = (line, tag) =>
    '<tr>' +
    cells(line)
      .map(
        (cell, index) =>
          '<' + tag + (alignment[index] ?? '') + '>' + inlineCode(cell) + '</' + tag + '>',
      )
      .join('') +
    '</tr>';
  return (
    '<div class="table-wrap"><table><thead>' +
    row(header, 'th') +
    '</thead><tbody>' +
    rows.map(line => row(line, 'td')).join('') +
    '</tbody></table></div>'
  );
}

function buildPage() {
  const file = 'docs/content/build/build.md';
  const source = read(file);
  const [, title, building] = source.match(/^## ([^\n]+)\n([\s\S]*)$/) ?? [];
  if (!title) throw Error(file + ' is missing its title.');
  const blocks = building.split(/^```sh\n([\s\S]*?)^```[ \t]*$/m);
  const body = blocks
    .map((block, index) => {
      if (index % 2) {
        return (
          '<div class="code-block"><pre tabindex="0"><code class="language-sh">' +
          escape(block.trimEnd()) +
          '</code></pre></div>'
        );
      }
      return block
        .trim()
        .split(/\n\s*\n/)
        .filter(Boolean)
        .map(paragraph =>
          paragraph.startsWith('|')
            ? buildTable(paragraph)
            : '<p>' + inlineCode(paragraph) + '</p>',
        )
        .join('');
    })
    .join('');
  return page(
    buildUrl,
    title,
    heading(title) + '<section class="doc-section">' + body + '</section>',
  );
}

function examplesPage() {
  return page(
    examplesUrl,
    'Examples',
    heading('Examples', 'Source code from the repository and documentation assets.') +
      '<div class="example-list">' +
      samples
        .map(sample => entryRow(path.posix.basename(sample.url), sample.title, sample.summary))
        .join('') +
      '</div>',
  );
}

function samplePage(sample) {
  const index = samples.indexOf(sample);
  const code = read(sample.file).trimEnd();
  return page(
    sample.url,
    sample.title,
    entryHeading(
      sample.title,
      sample.summary,
      'Examples',
      'index',
      samples[index - 1],
      samples[index + 1],
    ) +
      '<div class="doc-section">' +
      codeBlock(code, path.posix.basename(sample.file), 'code-example') +
      '</div>',
    { active: examplesUrl },
  );
}

// Routes shared by the preview server and static export.
const assets = new Map([
  [logo, ['docs/' + logo, 'image/svg+xml']],
  ['assets/css/site.css', ['docs/assets/css/site.css', 'text/css']],
  [interFont, ['docs/' + interFont, 'font/woff2']],
  ...['site', 'syntax'].map(name => {
    const file = 'assets/js/' + name + '.js';
    return [file, ['docs/' + file, 'text/javascript']];
  }),
  ...samples.map(({ sourceUrl, file }) => [sourceUrl, [file, 'text/plain']]),
]);

const fixedPages = new Map([
  ['index', overview],
  [typesUrl, typesPage],
  [buildUrl, buildPage],
  [examplesUrl, examplesPage],
]);
const collectionPages = new Map([
  [referenceUrl, catalog],
  ...[...headerCollections, ...legacyHeaderCollections].map(collection => [
    collection.url,
    entries => headerCollectionPage(collection, entries),
  ]),
]);

function resolveRoute(route, entries) {
  if (assets.has(route)) {
    const [file, type] = assets.get(route);
    return [type, type === 'font/woff2' ? fs.readFileSync(path.join(project, file)) : read(file)];
  }

  if (fixedPages.has(route)) return ['text/html', fixedPages.get(route)()];
  const sample = samples.find(item => item.url === route);
  if (sample) return ['text/html', samplePage(sample)];

  entries ??= loadEntries();
  if (route === 'catalog.json') {
    return [
      'application/json',
      JSON.stringify({
        documents: entries.map(({ name, summary, url }) => ({ name, summary, url })),
      }),
    ];
  }
  const collectionPage = collectionPages.get(route);
  if (collectionPage) return ['text/html', collectionPage(entries)];
  const source = entries.find(entry => entry.sourceUrl === route);
  if (source) return ['text/plain', read('docs/' + source.sourceUrl)];
  const entry = entries.find(item => item.url === route);
  if (entry) return ['text/html', renderEntry(entry, entries)];
}

function legacyRoutes(entries) {
  const routes = new Map();
  const referenceGroups = ['screen', 'input', 'datetime', 'sound', 'settings', 'item'];
  const sourceGroups = ['functions', ...referenceGroups, 'getsys', 'menusys'];
  const referencePages = [...fixedPages.keys(), ...collectionPages.keys(), ...entries.map(entry => entry.url)]
    .filter(route => /^reference\/[a-z0-9]+$/.test(route));

  for (const group of referenceGroups) {
    const parent = 'reference/' + group;
    routes.set(parent, referenceUrl);
    for (const target of referencePages) {
      routes.set(parent + '/' + path.posix.basename(target), target);
    }
  }
  for (const { sourceUrl } of entries) {
    const filename = path.posix.basename(sourceUrl);
    if (!/^[a-z0-9]+\.c$/.test(filename)) continue;
    for (const group of sourceGroups) {
      routes.set('content/' + group + '/' + filename, sourceUrl);
    }
  }

  routes.set('reference/typy', typesUrl);
  routes.set('reference/item', itemUrl);
  routes.set('reference/item/index', itemUrl);
  routes.set(itemUrl + '/index', itemUrl);
  return routes;
}

function redirectPage(route, target) {
  // Use the HTML filename to bypass directory-index routing for targets such as reference/items.
  const href = escape(path.posix.relative(path.posix.dirname(route), target + '.html'));
  return `<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <title>Page moved · ${siteTitle}</title>
  <link rel="canonical" href="${href}">
  <script>location.replace(document.querySelector('link[rel=canonical]').href + location.search + location.hash);</script>
  <meta http-equiv="refresh" content="0; url=${href}">
</head>
<body><a href="${href}">Continue to the documentation</a></body>
</html>
`;
}

// Serve the local preview and handle legacy routes.
function createDocServer() {
  return http.createServer((req, res) => {
    function send(status, type, body) {
      res.writeHead(status, {
        'Content-Type': Buffer.isBuffer(body) ? type : type + '; charset=utf-8',
        'Cache-Control': type === 'font/woff2' ? 'public, max-age=86400' : 'no-store',
        'X-Content-Type-Options': 'nosniff',
      });
      res.end(req.method === 'HEAD' ? undefined : body);
    }

    if (req.method !== 'GET' && req.method !== 'HEAD') {
      res.setHeader('Allow', 'GET, HEAD');
      return send(405, 'text/plain', 'Method not allowed');
    }
    let url;
    let route;
    try {
      url = new URL(req.url, 'http://localhost');
      route = decodeURIComponent(url.pathname.slice(1));
    } catch {
      return send(400, 'text/plain', 'Invalid URL');
    }
    if (!route || route.endsWith('/')) route += 'index';
    // Accept bookmarks from the earlier static documentation.
    route = route.replace(/\.html$/, '');
    try {
      const result = resolveRoute(route);
      if (result) return send(200, ...result);
      const target = ['reference', 'examples', 'reference/build'].includes(route)
        ? route + '/index'
        : legacyRoutes(loadEntries()).get(route);
      if (target) {
        res.writeHead(308, { Location: '/' + target + url.search, 'Cache-Control': 'no-store' });
        return res.end();
      }
      send(404, 'text/plain', 'Page not found.');
    } catch (error) {
      console.error(error.message);
      send(500, 'text/plain', 'Unable to read the documentation.');
    }
  });
}

// Writes every page and file of the documentation to a directory, for a static server such as GitHub Pages.
// A page goes to route + '.html'; regular navigation uses extensionless links.
function exportSite(directory) {
  const entries = loadEntries();
  const routes = new Set([
    ...fixedPages.keys(),
    ...collectionPages.keys(),
    'catalog.json',
    ...samples.map(sample => sample.url),
    ...assets.keys(),
    ...entries.flatMap(entry => [entry.url, entry.sourceUrl]),
  ]);
  function write(route, body) {
    const file = path.join(directory, route);
    fs.mkdirSync(path.dirname(file), { recursive: true });
    fs.writeFileSync(file, body);
  }
  for (const route of routes) {
    const [type, body] = resolveRoute(route, entries);
    write(type === 'text/html' ? route + '.html' : route, body);
  }

  let count = routes.size;
  for (const [route, target] of legacyRoutes(entries)) {
    if (routes.has(route)) continue;
    if (route.endsWith('.c')) {
      // Static hosts can serve the original C source directly at its previous URL.
      write(route, fs.readFileSync(path.join(directory, target)));
    } else {
      write(route + '.html', redirectPage(route, target));
    }
    count++;
  }
  return count;
}

if (require.main === module) {
  const out = process.argv.indexOf('--out');
  if (out > 1) {
    const directory = path.resolve(process.argv[out + 1] ?? path.join(site, '_site'));
    console.log('xDev-WTUI: ' + exportSite(directory) + ' files in ' + directory);
  } else {
    const port = Number(process.argv[2] ?? process.env.PORT ?? 3000);
    const server = createDocServer();
    server.on('error', error => {
      console.error(error.message);
      process.exitCode = 1;
    });
    server.listen(port, '127.0.0.1', () => {
      console.log('xDev-WTUI: http://127.0.0.1:' + server.address().port + '/');
    });
  }
}

module.exports = { createDocServer, exportSite };
