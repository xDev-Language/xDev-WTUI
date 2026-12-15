'use strict';

const fs      = require('node:fs');
const http    = require('node:http');
const path    = require('node:path');
const site    = path.resolve(__dirname, '..');
const project = path.resolve(site, '..');

const htmlChars = { '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' };

const read       = file => fs.readFileSync(path.join(project, file), 'utf8').replace(/\r\n/g, '\n');
const escape     = text => String(text).replace(/[&<>"']/g, c => htmlChars[c]);
const inlineCode = text => escape(text).replace(/`([^`\n]+)`/g, '<code>$1</code>');

/* ---------------------------------------------------------------------------------------------
   Documentation blocks: the $DOC$ ... $DOCEND$ comment of a .c file
   --------------------------------------------------------------------------------------------- */

const docBlock = /\/\*(?:(?!\*\/)[\s\S])*?\$DOC\$((?:(?!\*\/)[\s\S])*?)\$DOCEND\$(?:(?!\*\/)[\s\S])*?\*\//;

// Split the block into its $NAME$ sections; start and end give the place of the comment in the file
function readDocBlock(source) {
  const comment = source.match(docBlock);
  if (!comment) return null;

  const body     = comment[1].replace(/^[ \t]*\*[ \t]?/gm, '');
  const sections = new Map();
  const markers  = [...body.matchAll(/^[ \t]*\$([A-Z]+)\$[ \t]*$/gm)];

  markers.forEach((marker, i) => {
    const from = marker.index + marker[0].length;
    sections.set(marker[1], body.slice(from, markers[i + 1]?.index).trim());
  });
  return { sections, start: comment.index, end: comment.index + comment[0].length };
}

// The screenshots listed in $IMAGE$, one file name per line; they lie in images/ beside the source
function exampleImages(sourceUrl, sections) {
  const value = sections?.get('IMAGE');
  if (!value) return [];

  const directory = path.posix.dirname(sourceUrl);
  return value.split('\n').map(line => line.trim()).filter(Boolean).map(filename => {
    if (!/^[^/\\:\x00]+\.png$/i.test(filename))
      throw Error(sourceUrl + ': invalid $IMAGE$ filename ' + filename);
    return directory + '/images/' + filename;
  });
}

// One documented function; a program that follows the block becomes its example
function loadEntry(directory, filename) {
  const sourceUrl = directory + '/' + filename;
  const source = read('docs/' + sourceUrl);
  const doc = readDocBlock(source);
  if (!doc) throw Error(sourceUrl + ': missing documentation block $DOC$ ... $DOCEND$');

  const { sections } = doc;
  for (const key of ['NAME', 'ONELINER', 'SYNTAX']) {
    if (!sections.get(key)) throw Error(sourceUrl + ': missing section $' + key + '$');
  }
  const program = source.slice(doc.end).trim();
  if (!sections.get('EXAMPLES') && /\bint\s+main\s*\(/.test(program)) {
    sections.set('EXAMPLES', program);
  }

  return {
    name: sections.get('NAME'),
    signature: sections.get('SYNTAX'),
    summary: sections.get('ONELINER').replace(/\s+/g, ' '),
    sections,
    images: exampleImages(sourceUrl, sections),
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
    .sort((a, b) => collator.compare(a.name, b.name));
}

/* ---------------------------------------------------------------------------------------------
   Examples, collections and the addresses of the pages
   --------------------------------------------------------------------------------------------- */

const samples = [
  ...[
    ['app-01', 'Browse and edit customer records in a window with menus and scroll bars.'],
    ['app-02', 'Show a customer list and the selected customer’s invoices and payments in linked windows.'],
    ['app-03', 'Open and edit multiple documents in their own windows.'],
    ['app-04', 'Edit a text file in a window with File and Edit menus.'],
    ['app-05', 'Edit a customer record in a dialog with text fields, selection controls, and a memo.'],
  ].map(([name, summary]) => ({
    title: name + '.c',
    url: 'examples/' + name,
    file: 'docs/content/examples/' + name + '.c',
    sourceUrl: 'examples/' + name + '.c',
    summary,
  })),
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
].sort((a, b) => collator.compare(path.posix.basename(a.file), path.posix.basename(b.file)));

const typesUrl      = 'reference/types';
const objectsUrl    = 'reference/objects';
const objectsTitle  = 'Objects';
const typesTitle    = 'Types';
const referenceUrl  = 'reference/index';
const terminalUrl   = 'reference/terminal';
const terminalTitle = 'General Terminal';
const itemUrl       = 'reference/items';
const itemTitle     = 'Item';
const graphicsUrl   = 'reference/graphics';
const graphicsTitle = 'Lightweight Graphics';
const classesHeader = 'include/xdev-classes.h';

const functionsCollection = { url: referenceUrl, title: 'Functions', directory: 'content/functions' };
const headerCollections = [
  {
    url: terminalUrl,
    title: terminalTitle,
    first: 'GtDateAdd',
    directory: 'content/terminal',
    lead: 'Support for window and desktop settings depends on the active terminal driver.',
  },
  {
    url: itemUrl,
    title: itemTitle,
    first: 'ItemNew',
    directory: 'content/items',
    lead: 'An ITEM holds a value such as a string, number, date, or array. Use these functions to check its type, read or change its value, and work with array elements.',
  },
  { url: graphicsUrl, title: graphicsTitle, first: 'GDispBegin', directory: 'content/graphics' },
  {
    url: 'reference/tbcolumn',
    title: 'TBColumn',
    header: 'include/xdev-tbcolumn.h',
    source: 'src/xdev-tbcolumn.c',
    sections: [
      ['Creating and freeing', 'TBColumnFree'],
      ['Properties', 'TBColumnGetBlockC'],
      ['Methods', 'TBColumnSetStyle'],
    ],
    directory: 'content/tbcolumn',
    lead: 'Define a data column for a TBrowse display. Each column has a callback that returns the value for the current row.',
  },
  {
    url: 'reference/tbrowse',
    title: 'TBrowse',
    header: 'include/xdev-tbrowse.h',
    source: 'src/xdev-tbrowse.c',
    variables: ['TBrowseGetColCount'],
    sections: [
      ['Creating and freeing', 'TBrowseFree'],
      ['Miscellaneous methods', 'TBrowseAddColumn'],
      ['Properties', 'TBrowseGetAutoLite'],
      ['Miscellaneous methods', 'TBrowseColorRect'],
      ['Cursor movement methods', 'TBrowseDown'],
      ['Miscellaneous methods', 'TBrowseApplyKey'],
    ],
    directory: 'content/tbrowse',
    lead: 'Display and navigate a table of data in a terminal. The application supplies callbacks to move the data source.',
  },
  {
    url: 'reference/get',
    title: 'Get',
    header: classesHeader,
    source: 'src/xdev-get.c',
    sections: [
      ['Creating and freeing', 'GetFree'],
      ['Properties', 'GetGetBadDate'],
      ['State change methods', 'GetAssign'],
      ['Cursor movement methods', 'GetEnd'],
      ['Editing methods', 'GetBackspace'],
      ['Text entry methods', 'GetInsert'],
    ],
    directory: 'content/get',
    lead: 'Edit one variable of type C, D, L or N in a field of the terminal, with a picture, a caption and WHEN and VALID callbacks.',
  },
  {
    url: 'reference/menuitem',
    title: 'MenuItem',
    header: 'include/xdev-menuitem.h',
    source: 'src/xdev-menuitem.c',
    sections: [
      ['Creating and freeing', 'MenuItemFree'],
      ['Properties', 'MenuItemGetBlock'],
    ],
    directory: 'content/menuitem',
    lead: 'Create a menu item that calls a block, opens a submenu, or separates groups of items.',
  },
  {
    url: 'reference/popupmenu',
    title: 'PopUpMenu',
    header: 'include/xdev-popupmenu.h',
    source: 'src/xdev-popupmenu.c',
    prefix: 'PopUp',
    sections: [
      ['Creating and freeing', 'PopUpFree'],
      ['Properties', 'PopUpGetBorder'],
      ['Methods', 'PopUpAddItem'],
    ],
    directory: 'content/popupmenu',
    lead: 'Build and display a terminal pop-up menu with selectable items, separators, and submenus.',
  },
  {
    url: 'reference/topbarmenu',
    title: 'TopBarMenu',
    header: 'include/xdev-topbarmenu.h',
    source: 'src/xdev-topbarmenu.c',
    prefix: 'TopBar',
    sections: [
      ['Creating and freeing', 'TopBarFree'],
      ['Properties', 'TopBarGetCargo'],
      ['Methods', 'TopBarAddItem'],
    ],
    directory: 'content/topbarmenu',
    lead: 'Build the main menu of a terminal application from items that call a function or open pop-up menus.',
  },
  {
    url: 'reference/checkbox',
    title: 'CheckBox',
    header: 'include/xdev-checkbox.h',
    source: 'src/xdev-checkbox.c',
    sections: [
      ['Creating and freeing', 'CheckBoxFree'],
      ['Properties', 'CheckBoxGetBuffer'],
      ['Methods', 'CheckBoxDisplay'],
    ],
    directory: 'content/checkbox',
    lead: 'Display a two-state terminal control with a caption and callbacks for focus and checked-state changes.',
  },
  {
    url: 'reference/pushbutton',
    title: 'PushButton',
    header: 'include/xdev-pushbutton.h',
    source: 'src/xdev-pushbutton.c',
    sections: [
      ['Creating and freeing', 'PushButtonFree'],
      ['Properties', 'PushButtonGetBuffer'],
      ['Methods', 'PushButtonDisplay'],
    ],
    directory: 'content/pushbutton',
    lead: 'Display a terminal button and run a callback when it is activated.',
  },
  {
    url: 'reference/radiobutto',
    title: 'RadioButto',
    header: 'include/xdev-radiobutto.h',
    source: 'src/xdev-radiobutto.c',
    sections: [
      ['Creating and freeing', 'RadioButtoFree'],
      ['Properties', 'RadioButtoGetBuffer'],
      ['Methods', 'RadioButtoDisplay'],
    ],
    directory: 'content/radiobutto',
    lead: 'Draw a radio button with a caption and accelerator, and use it in a group of mutually exclusive choices.',
  },
  {
    url: 'reference/radiogroup',
    title: 'RadioGroup',
    header: 'include/xdev-radiogroup.h',
    source: 'src/xdev-radiogroup.c',
    sections: [
      ['Creating and freeing', 'RadioGroupFree'],
      ['Properties', 'RadioGroupGetBottom'],
      ['Methods', 'RadioGroupAddItem'],
    ],
    directory: 'content/radiogroup',
    lead: 'Group radio buttons into mutually exclusive choices and manage their selection and focus.',
  },
  {
    url: 'reference/scrollbar',
    title: 'ScrollBar',
    header: 'include/xdev-scrollbar.h',
    source: 'src/xdev-scrollbar.c',
    sections: [
      ['Creating and freeing', 'ScrollBarFree'],
      ['Properties', 'ScrollBarGetBarLength'],
      ['Methods', 'ScrollBarDisplay'],
    ],
    directory: 'content/scrollbar',
    lead: 'Draw a vertical or horizontal scroll bar, position its thumb, and identify clicks on its parts.',
  },
  {
    url: 'reference/listbox',
    title: 'ListBox',
    header: 'include/xdev-listbox.h',
    source: 'src/xdev-listbox.c',
    sections: [
      ['Creating and freeing', 'ListBoxFree'],
      ['Properties', 'ListBoxGetBottom'],
      ['Methods', 'ListBoxAddItem'],
    ],
    directory: 'content/listbox',
    lead: 'Present selectable items in an always-open or drop-down list with an optional vertical scroll bar.',
  },
  {
    url: 'reference/buttonbar',
    title: 'ButtonBar',
    header: classesHeader,
    source: 'src/xdev-buttonbar.c',
    sections: [
      ['Creating and freeing', 'ButtonBarFree'],
      ['Properties', 'ButtonBarGetCargo'],
      ['Methods', 'ButtonBarAddItem'],
    ],
    directory: 'content/buttonbar',
    lead: 'Display actions on the last terminal row and activate them with the mouse or shortcut keys.',
  },
  {
    url: 'reference/sidebar',
    title: 'Sidebar',
    header: classesHeader,
    source: 'src/xdev-sidebar.c',
    variables: ['SidebarGetItemCount'],
    sections: [
      ['Creating and freeing', 'SidebarFree'],
      ['Properties', 'SidebarGetActive'],
      ['Methods', 'SidebarAddItem'],
    ],
    directory: 'content/sidebar',
    lead: 'Display a menu along the side of the terminal with groups that expand in place.',
  },
  {
    url: 'reference/error',
    title: 'Error',
    header: classesHeader,
    source: 'src/xdev-error.c',
    sections: [
      ['Creating and freeing', 'ErrorNew'],
      ['Properties', 'ErrorGetArgs'],
    ],
    unlisted: ['SequenceBegin', 'SequenceEnd'],
    directory: 'content/error',
    lead: 'Describe a runtime error: what failed, in which subsystem, how severe it is and how the program can recover.',
  },
];
const legacyHeaderCollections = [
  {
    url: 'reference/getsys',
    title: 'GetSys',
    header: classesHeader,
    source: 'src/xdev-getsys.c',
    sections: [
      ['READ', 'GetActive'],
    ],
    lead: 'Run a READ: edit a list of Get objects with the keyboard and the mouse.',
  },
  {
    url: 'reference/menusys',
    title: 'MenuSys',
    header: classesHeader,
    source: 'src/xdev-menusys.c',
    sections: [
      ['Shortcut keys', 'IsShortCut'],
      ['MenuModal()', 'MenuModal'],
    ],
    lead: 'Run a top bar menu, dispatch item shortcuts, and connect the menu to a READ.',
  },
];
const byTitle = (a, b) => collator.compare(a.title, b.title);
const objectCollections = headerCollections.filter(collection => collection.source).sort(byTitle);
const memberSummaries = {
  'TBColumn.block': 'The callback that returns the value of the column, one form for each type',
  'TBColumn.defColor': 'The four default color indices of the column',
  'Get.original': 'The value of the variable when the Get got input focus',
  'Get.checkBox': 'The check box used as the control of the Get, or NULL',
  'Get.listBox': 'The list box used as the control of the Get, or NULL',
  'Get.pushButton': 'The push button used as the control of the Get, or NULL',
  'Get.radioGroup': 'The radio group used as the control of the Get, or NULL',
  'Get.tBrowse': 'The browse used as the control of the Get, or NULL',
  'RadioButto.data': 'The data string associated with the radio button',
  'RadioGroup.textValue': 'The data of the selected radio button, or its caption when it has no data',
  'RadioGroup.value': 'The position of the selected radio button, or 0 when none is selected',
  'ListBox.textValue': 'The data of the selected item, or its text when it has no data',
  'ListBox.value': 'The position of the selected item, or 0 when none is selected',
  'Sidebar.active': 'The position of the last chosen item, counting the items of the submenus',
  'Sidebar.cargo': 'The application data pointer stored on the sidebar',
  'Sidebar.colorSpec': 'The color specification of the sidebar',
  'Sidebar.current': 'The number of the highlighted line, or 0 when there is none',
  'Sidebar.itemCount': 'The number of items in the sidebar',
  'Sidebar.title': 'The title shown at the top of the sidebar',
  AtGet: 'Draw a Get with its delimiters and return it',
  ErrorBlock: 'Set the handler called for runtime errors and return the previous one',
  ErrorBlockGet: 'Return the current error handler and its data pointer',
  ListBoxRemoveVScroll: 'Detach the vertical scroll bar and return it to the caller',
  MenuItemRemovePopUp: 'Detach the submenu and return it to the caller',
  PopUpRemoveItem: 'Remove an item from the menu and return it to the caller',
  PopUpReplaceItem: 'Replace an item and return the old one to the caller',
  RadioGroupRemoveItem: 'Remove a radio button from the group and return it to the caller',
  TopBarRemoveItem: 'Remove an item from the menu bar and return it to the caller',
  TopBarReplaceItem: 'Replace an item and return the old one to the caller',
  SidebarAddItem: 'Append an item to the sidebar',
  SidebarApplyKey: 'Handle a key or mouse event and report the chosen item',
  SidebarDisplay: 'Draw the sidebar down to the last screen row',
  SidebarGetItem: 'Return the menu item at a given position',
  SidebarHitTest: 'Return the number of the sidebar line at a screen position',
};
const referenceNavigation = [
  ...headerCollections.filter(collection => !collection.source),
  { url: typesUrl, title: typesTitle },
].sort(byTitle);

const buildUrl    = 'reference/build/index';
const buildTitle  = 'Building';
const examplesUrl = 'examples/index';
const logo        = 'assets/images/logo-wtui.svg';
const interFont   = 'assets/fonts/InterVariable.woff2';
const projectName = 'xDev-WTUI';
const siteTitle   = projectName + ' Documentation';

/* ---------------------------------------------------------------------------------------------
   Pages: the common layout and the parts of a page
   --------------------------------------------------------------------------------------------- */

// The whole HTML page around content; file is the address of the page, without .html
function page(file, title, content, options = {}) {
  const base = '../'.repeat(file.split('/').length - 1);
  const active = options.active ?? file;
  const sidebarLink = (url, text) => {
    const on = active === url;
    return '<a class="sidebar-link' + (on ? ' active' : '') + '" href="' + base + url + '"' +
      (on ? ' aria-current="page"' : '') + '>' + escape(text) + '</a>';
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
        ${sidebarLink(objectsUrl, objectsTitle)}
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
  return '<header class="page-heading"><h1>' + escape(title) + '</h1>' +
    (lead ? '<p>' + escape(lead) + '</p>' : '') + '</header>';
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
  return entries.map(e => entryRow(path.posix.basename(e.url), e.name, e.summary)).join('\n');
}

// The list of all functions, grouped by the first letter
function catalog(entries) {
  const { url, title } = functionsCollection;
  const functions = entries.filter(e => e.collection === functionsCollection);
  const byLetter  = Map.groupBy(functions, e => e.name[0].toUpperCase());
  const alphabet  = [...byLetter.keys()].map(letter => '<a href="#letter-' + letter + '">' + letter + '</a>');
  const sections  = [...byLetter].map(([letter, list]) => `<section id="letter-${letter}" class="letter-group">
    <h2>${letter}</h2>
    <div>${functionRows(list)}</div>
  </section>`);

  return page(url, title,
    heading(title) + '<nav class="alphabet" aria-label="Jump to letter">' + alphabet.join('') + '</nav>' +
      sections.join('\n'));
}

function prototypes(header) {
  return [...read(header).matchAll(/^[ \t]*([A-Za-z_][\w \t*]*?\b([A-Za-z_]\w*)\([^;{}]*\);)[ \t]*$/gm)]
    .map(([, text, name]) => ({ name, signature: text.trim().replace(/\s+/g, ' ') }));
}

function definitions(source) {
  return [...read(source).matchAll(/^[A-Za-z_][\w \t*]*?\b([A-Za-z_]\w*)\([^;{}]*\)[ \t]*\n\{/gm)].map(([, name]) => name);
}

function headerDeclarations(collection) {
  const { header = 'include/xdev-wtui.h', unlisted = [] } = collection;
  const declarations = prototypes(header).filter(({ name }) => !unlisted.includes(name));
  if (collection.source) {
    const defined = new Set(definitions(collection.source));
    return declarations.filter(({ name }) => defined.has(name));
  }

  const names = declarations.map(({ name }) => name);
  const start = names.indexOf(collection.first);
  if (start < 0) throw Error(header + ' does not declare ' + collection.first + ', the first function of ' + collection.title + '.');
  const ends = headerCollections
    .filter(peer => !peer.source && (peer.header ?? 'include/xdev-wtui.h') === header)
    .map(peer => names.indexOf(peer.first))
    .filter(index => index > start);
  return declarations.slice(start, ends.length ? Math.min(...ends) : names.length);
}

// A function with a documentation file gets a link to it, any other one only its prototype
function signatureList(declarations, cards) {
  const rows = declarations.map(({ name, signature }) => {
    const entry = cards.get(name);
    const row = entry
      ? entryRow(path.posix.basename(entry.url), entry.name, entry.summary)
      : `<span class="entry-row"><code>${escape(signature)}</code></span>`;
    return `<li id="${name.toLowerCase()}">${row}</li>`;
  });
  return '<ul class="signature-list" role="list">' + rows.join('\n') + '</ul>';
}

function sectionFunctions(collection, declarations) {
  const remaining = new Map(declarations.map(d => [d.name, d]));
  const order = definitions(collection.source);
  const starts = collection.sections.map(([title, first]) => {
    const index = order.indexOf(first);
    if (index < 0) throw Error(collection.source + ' does not define ' + first + ', the first function of ' + title + '.');
    return index;
  });
  const sections = new Map(collection.sections.map(([title]) => [title, []]));

  order.forEach((name, index) => {
    const section = starts.findLastIndex(start => start <= index);
    if (section >= 0 && remaining.has(name)) {
      sections.get(collection.sections[section][0]).push(remaining.get(name));
      remaining.delete(name);
    }
  });

  if (remaining.size) sections.set('Other functions', [...remaining.values()]);
  return sections;
}

function objectMembers(collection, declarations) {
  const { prefix = collection.title, variables = [] } = collection;
  const accessor = new RegExp('^' + prefix + '(Get|Set)([A-Z]\\w*)$');
  const sections = sectionFunctions(collection, declarations);
  const names = new Set(declarations.map(({ name }) => name));
  const functions = sections.get('Creating and freeing');
  const properties = new Map();
  const methods = new Map();

  for (const [title, functions] of sections) {
    if (title === 'Creating and freeing') continue;
    for (const declaration of functions) {
      const { name } = declaration;
      const match = name.match(accessor);
      if (match && (title === 'Properties' || variables.includes(name))) {
        const typed = [...'CDLN'].every(type => names.has(name.slice(0, -1) + type));
        const member = typed ? match[2].slice(0, -1) : match[2];
        const variable = member[0].toLowerCase() + member.slice(1);
        if (!properties.has(variable)) properties.set(variable, []);
        properties.get(variable).push(declaration);
      } else {
        const group = title === 'Properties' ? 'Methods' : title;
        if (!methods.has(group)) methods.set(group, []);
        methods.get(group).push(declaration);
      }
    }
  }

  const byName = (a, b) => collator.compare(a.name, b.name);
  const isFree = ({ name }) => Number(name === prefix + 'Free');
  const isLifetime = declaration => isFree(declaration) || declaration.name.startsWith(prefix + 'New');
  for (const functions of methods.values()) functions.sort(byName);
  return {
    lifetime: functions.filter(isLifetime).sort((a, b) => isFree(a) - isFree(b) || byName(a, b)),
    related: functions.filter(declaration => !isLifetime(declaration)).sort(byName),
    properties: [...properties].sort(([a], [b]) => collator.compare(a, b)),
    methods: [...methods].sort(([a], [b]) => Number(a.startsWith('Miscellaneous')) - Number(b.startsWith('Miscellaneous'))),
  };
}

function memberLink({ name, signature }, cards) {
  const entry = cards.get(name);
  return entry
    ? `<a id="${name.toLowerCase()}" href="${escape(path.posix.basename(entry.url))}">${escape(name)}()</a>`
    : `<span id="${name.toLowerCase()}" title="${escape(signature)}">${escape(name)}()</span>`;
}

function memberTable(rows) {
  return '<table class="member-table"><tbody>' + rows.map(([name, summary, functions]) =>
    `<tr><th scope="row">${name}</th><td>${summary}${functions ? `<div class="member-functions">${functions}</div>` : ''}</td></tr>`,
  ).join('\n') + '</tbody></table>';
}

function memberSummary(declaration, cards) {
  const entry = cards.get(declaration.name);
  const summary = entry?.summary ?? memberSummaries[declaration.name];
  return summary ? escape(summary) : `<code>${escape(declaration.signature)}</code>`;
}

function functionTable(functions, cards) {
  return memberTable(functions.map(declaration => [memberLink(declaration, cards), memberSummary(declaration, cards)]));
}

function variableSummary(name, functions, collection, cards) {
  const override = memberSummaries[collection.title + '.' + name];
  if (override) return escape(override);
  const summary = memberSummary(functions.find(declaration => cards.has(declaration.name)) ?? functions[0], cards)
    .replace(/^(?:Return|Get|Read) /, '');
  return summary[0].toUpperCase() + summary.slice(1);
}

function variableTable(variables, collection, cards) {
  return memberTable(variables.map(([name, functions]) => [
    escape(name),
    variableSummary(name, functions, collection, cards),
    functions.map(declaration => memberLink(declaration, cards)).join(' '),
  ]));
}

function objectSections(collection, declarations, cards) {
  const { lifetime, related, properties, methods } = objectMembers(collection, declarations);
  const section = (title, content) =>
    `<section class="doc-section object-section" id="${title.toLowerCase().replace(/ /g, '-')}"><h2>${title}</h2>${content}</section>`;
  const groups = methods.map(([title, functions]) =>
    (title === 'Methods' ? '' : `<h3>${escape(title)}</h3>`) + functionTable(functions, cards));
  return section('Creating and freeing', functionTable(lifetime, cards)) +
    section('Properties', variableTable(properties, collection, cards)) +
    (groups.length ? section('Methods', groups.join('')) : '') +
    (related.length ? section('Related functions', functionTable(related, cards)) : '');
}

function objectsPage() {
  const rows = objectCollections.map(({ url, title, lead }) =>
    [`<a href="${path.posix.basename(url)}">${escape(title)} object</a>`, escape(lead)]);
  return page(objectsUrl, objectsTitle, heading(objectsTitle) + memberTable(rows));
}

function headerSections(collection, declarations, cards) {
  return [...sectionFunctions(collection, declarations)].map(([title, functions]) =>
    `<section class="doc-section" id="${escape(title.toLowerCase().replace(/ /g, '-'))}"><h2>${escape(title)}</h2>${signatureList(functions, cards)}</section>`,
  ).join('');
}

function headerCollectionPage(collection, entries) {
  const cards = new Map(entries.map(entry => [entry.name, entry]));
  const declarations = headerDeclarations(collection);
  if (objectCollections.includes(collection)) {
    const index = objectCollections.indexOf(collection);
    const title = collection.title + ' object';
    return page(collection.url, title,
      entryHeading(title, collection.lead, objectsTitle, path.posix.basename(objectsUrl),
        objectCollections[index - 1], objectCollections[index + 1]) + objectSections(collection, declarations, cards),
      { active: objectsUrl });
  }
  const content = collection.source
    ? headerSections(collection, declarations, cards)
    : signatureList(declarations, cards);
  return page(collection.url, collection.title, heading(collection.title, collection.lead) + content);
}

function navigation(previous, next) {
  const item = (peer, direction, label) =>
    peer
      ? `<a class="entry-nav-button" rel="${direction}" href="${path.posix.basename(peer.url)}" title="${escape(peer.name ?? peer.title)}">${label}</a>`
      : `<button class="entry-nav-button" type="button" disabled>${label}</button>`;
  return '<nav class="entry-navigation" aria-label="Navigate between entries">' +
    item(previous, 'prev', 'Previous entry') + item(next, 'next', 'Next entry') + '</nav>';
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

// Paragraphs are divided by an empty line
function paragraphs(value) {
  return value.trim().split(/\n\s*\n/).filter(Boolean).map(p => '<p>' + inlineCode(p) + '</p>').join('');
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
    const [first, ...rest] = description.join('\n').trim().replace(/^[-–—](?:\s+|$)/, '').split(/\n\s*\n/);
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

function renderExampleImages(route, images, title) {
  return images.map(image => {
    const url = path.posix.relative(path.posix.dirname(route), image)
      .split('/').map(encodeURIComponent).join('/');
    return '<img class="example-image" src="' + escape(url) + '" alt="' +
      escape('Screenshot of ' + title) + '" loading="lazy" decoding="async">';
  }).join('');
}

function entryDetails(entry, peers) {
  const labels = [
    ['ARGUMENTS', 'Arguments'],
    ['RETURNS', 'Return value'],
    ['DESCRIPTION', 'Description'],
    ['KEYS', entry.name + '() navigation and editing keys'],
    ['CALLBACK', 'Editor callback'],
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
      } else if (key === 'KEYS') {
        body = buildTable(value);
      } else if (key === 'CALLBACK') {
        body = renderTextBlocks(value);
      } else if (key === 'EXAMPLES') {
        body = codeBlock(value, path.posix.basename(entry.sourceUrl), 'code-function-example') +
          renderExampleImages(entry.url, entry.images, entry.name);
      } else if (key === 'OUTPUT') {
        body = '<div class="code-block output-block"><pre tabindex="0"><code id="code-output">' +
          escape(value) + '</code></pre></div>';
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
      return '<section class="doc-section" id="' + key.toLowerCase() + '"><h2>' + label + '</h2>' +
        body + '</section>';
    })
    .join('');
}

function overview() {
  return page('index', siteTitle, read('docs/content/overview/index.html'), { overview: true });
}

// The page of one function; previous and next stay inside its collection
function renderEntry(entry, entries) {
  const peers = entries.filter(e => e.collection === entry.collection);
  const index = peers.indexOf(entry);
  const { title: collectionTitle, url: collectionUrl } = entry.collection;
  const top = entryHeading(entry.name, entry.summary, collectionTitle, path.posix.basename(collectionUrl),
    peers[index - 1], peers[index + 1]);

  return page(entry.url, entry.name,
    top + '<section class="doc-section" id="syntax"><h2>Syntax</h2>' +
      codeBlock(entry.signature, null, 'code-syntax') + '</section>' + entryDetails(entry, entries),
    { active: objectCollections.includes(entry.collection) ? objectsUrl : collectionUrl, description: entry.summary });
}

function typesPage() {
  const header = read('include/xdev-wtui.h');
  const boolStart = header.indexOf('#ifndef XBOOL_DEFINED');
  const boolType = header.slice(boolStart, header.indexOf('#endif', boolStart) + '#endif'.length);
  const constants = header.split('\n')
    .map(line => line.trim())
    .filter(line => /^#define\s+(?:NIL\b|IIF\b|UNUSED\b|MAX\b|MIN\b|Array\b|CLR_|SC_|IT_)/.test(line))
    .join('\n');

  return page(typesUrl, typesTitle,
    heading(typesTitle, 'Common declarations used by the functions in this reference.') +
      '<section class="doc-section"><h2>Boolean type</h2>' +
      codeBlock(boolType, 'xdev-wtui.h', 'code-types') +
      '</section>' +
      read('docs/content/types/values-and-arrays.html') +
      '<section class="doc-section"><h2>Constants and macros</h2>' +
      codeBlock(constants, 'xdev-wtui.h', 'code-macros') +
      '</section>');
}

// A Markdown table: the header row, the row of dashes with the alignment, then the data rows
function buildTable(block) {
  const [header, divider, ...rows] = block.split('\n');
  const cells = line => line.trim().slice(1, -1).split('|').map(cell => cell.trim());
  const alignment = cells(divider).map(marker => {
    if (!marker.endsWith(':')) return '';
    return marker.startsWith(':') ? ' class="align-center"' : ' class="align-right"';
  });
  const cell = (text, i, tag) => '<' + tag + (alignment[i] ?? '') + '>' + inlineCode(text) + '</' + tag + '>';
  const row  = (line, tag) => '<tr>' + cells(line).map((text, i) => cell(text, i, tag)).join('') + '</tr>';

  return '<div class="table-wrap"><table><thead>' + row(header, 'th') + '</thead><tbody>' +
    rows.map(line => row(line, 'td')).join('') + '</tbody></table></div>';
}

// Text with tables: a paragraph that starts with | is a table
function renderTextBlocks(value) {
  return value.trim().split(/\n\s*\n/).filter(Boolean)
    .map(p => (p.startsWith('|') ? buildTable(p) : '<p>' + inlineCode(p) + '</p>'))
    .join('');
}

function buildPage() {
  const file = 'docs/content/build/build.md';
  const source = read(file);
  const [, title, building] = source.match(/^## ([^\n]+)\n([\s\S]*)$/) ?? [];
  if (!title) throw Error(file + ' is missing its title.');

  // split() with a group gives text and the sh code in turns: text at even places, code at odd
  const blocks = building.split(/^```sh\n([\s\S]*?)^```[ \t]*$/m);
  const shell = code =>
    '<div class="code-block"><pre tabindex="0"><code class="language-sh">' + escape(code.trimEnd()) + '</code></pre></div>';
  const body = blocks.map((block, i) => (i % 2 ? shell(block) : renderTextBlocks(block))).join('');

  return page(buildUrl, title, heading(title) + '<section class="doc-section">' + body + '</section>');
}

function examplesPage() {
  const rows = samples.map(s => entryRow(path.posix.basename(s.url), s.title, s.summary));
  return page(examplesUrl, 'Examples',
    heading('Examples', 'Source code from the repository and documentation assets.') +
      '<div class="example-list">' + rows.join('') + '</div>');
}

function sampleSource(sample) {
  const source = read(sample.file);
  const doc = readDocBlock(source);
  const code = doc
    ? [source.slice(0, doc.start).trim(), source.slice(doc.end).trim()].filter(Boolean).join('\n\n')
    : source.trimEnd();
  const images = exampleImages(sample.file.slice('docs/'.length), doc?.sections);
  return { code, images, description: doc?.sections.get('DESCRIPTION') };
}

function samplePage(sample) {
  const index = samples.indexOf(sample);
  const { code, images, description } = sampleSource(sample);
  const top = entryHeading(sample.title, sample.summary, 'Examples', 'index',
    samples[index - 1], samples[index + 1]);

  return page(sample.url, sample.title,
    top + (description ? '<section class="doc-section" id="description"><h2>Description</h2>' + paragraphs(description) + '</section>' : '') +
      '<div class="doc-section">' + codeBlock(code, path.posix.basename(sample.file), 'code-example') +
      renderExampleImages(sample.url, images, sample.title) + '</div>',
    { active: examplesUrl });
}

/* ---------------------------------------------------------------------------------------------
   Routes: what each address returns, for the preview server and for the export alike
   --------------------------------------------------------------------------------------------- */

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
  [objectsUrl, objectsPage],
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

  if (/^content\/[\w-]+\/images\/[^/\\:\x00]+\.png$/i.test(route)) {
    const file = path.join(site, route);
    if (fs.existsSync(file)) return ['image/png', fs.readFileSync(file)];
    return;
  }

  if (fixedPages.has(route)) return ['text/html', fixedPages.get(route)()];
  const sample = samples.find(item => item.url === route);
  if (sample) return ['text/html', samplePage(sample)];

  entries ??= loadEntries();
  if (route === 'catalog.json') {
    const documents = entries.map(({ name, summary, url }) => ({ name, summary, url }));
    return ['application/json', JSON.stringify({ documents })];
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
  // The link names the .html file: a target such as reference/items is a directory as well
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

/* ---------------------------------------------------------------------------------------------
   Local preview: node build-doc.cjs [port]
   --------------------------------------------------------------------------------------------- */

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
    // Old bookmarks end in .html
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

/* ---------------------------------------------------------------------------------------------
   Static export: node build-doc.cjs --out [directory]
   --------------------------------------------------------------------------------------------- */

// Write all pages and files to a directory for a static host such as GitHub Pages. A page goes
// to route + '.html'; the links in the pages stay without the extension. Returns the file count
function exportSite(directory) {
  const entries = loadEntries();
  const routes = new Set([
    ...fixedPages.keys(),
    ...collectionPages.keys(),
    'catalog.json',
    ...samples.map(sample => sample.url),
    ...samples.flatMap(sample => sampleSource(sample).images),
    ...assets.keys(),
    ...entries.flatMap(entry => [entry.url, entry.sourceUrl, ...entry.images]),
  ]);
  function write(route, body) {
    const file = path.join(directory, route);
    fs.mkdirSync(path.dirname(file), { recursive: true });
    fs.writeFileSync(file, body);
  }
  for (const route of routes) {
    const result = resolveRoute(route, entries);
    if (!result) throw Error('Missing documentation asset: ' + route);
    const [type, body] = result;
    write(type === 'text/html' ? route + '.html' : route, body);
  }

  let count = routes.size;
  for (const [route, target] of legacyRoutes(entries)) {
    if (routes.has(route)) continue;
    if (route.endsWith('.c')) {
      // A .c file keeps its old address as a plain copy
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
