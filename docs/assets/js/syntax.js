'use strict';

// Colors the C code of the pages: every token goes into a span of the class token-<kind>
(() => {
  const control  = new Set('break case continue default do else for goto if return switch while'.split(' '));
  const keywords = new Set([
    'auto bool char const double enum extern float inline int long register restrict short signed',
    'sizeof static struct typedef union unsigned void volatile',
    '_Alignas _Alignof _Atomic _Bool _Complex _Generic _Noreturn _Static_assert _Thread_local',
    'xBool Get MemoEditBlock AChoiceBlock Term',
  ].join(' ').split(' '));
  const literals = new Set(['NULL', 'T', 'F', 'true', 'false']);

  // One alternative for each kind of token; the name of its group is the kind
  const patterns = [
    /(?<comment>\/\*[\s\S]*?(?:\*\/|$)|\/\/[^\n]*)/,
    /(?<directive>^[\t ]*#[\t ]*[a-z_]+\b)/,
    /(?<string>(?:u8|[LuU])?"(?:\\[\s\S]|[^"\\\n])*"|[LuU]?'(?:\\[\s\S]|[^'\\\n])*'|(?<=#[\t ]*include[\t ]*)<[^>\n]+>)/,
    /(?<number>\b0[xX][\da-fA-F]+[uUlL]*\b|(?:\b\d+(?:\.\d*)?|(?<![\w.])\.\d+)(?:[eE][+-]?\d+)?[fFuUlL]*)/,
    /(?<word>\b[a-zA-Z_]\w*\b)/,
    /(?<operator>->|<<|>>|&&|\|\||==|!=|<=|>=|\+\+|--|[+\-*/%&|^~=<>!?:;,.(){}\[\]])/,
  ];
  const tokens = new RegExp(patterns.map(p => p.source).join('|'), 'gm');

  // A word is told apart by its name; any other word is a function when ( follows it
  function classify(match, source) {
    const { word } = match.groups;

    if (!word) return Object.keys(match.groups).find(kind => match.groups[kind] !== undefined);
    if (control.has(word)) return 'control';
    if (keywords.has(word) || /^[A-Z]\w*Instance$/.test(word)) return 'keyword';
    if (literals.has(word)) return 'literal';
    if (/^[A-Z][A-Z0-9_]+$/.test(word)) return 'constant';
    return /^\s*\(/.test(source.slice(match.index + word.length)) ? 'function' : 'variable';
  }

  for (const code of document.querySelectorAll('code.language-c')) {
    const source = code.textContent;
    const fragment = document.createDocumentFragment();
    let offset = 0;

    for (const match of source.matchAll(tokens)) {
      const span = document.createElement('span');
      span.className = 'token-' + classify(match, source);
      span.textContent = match[0];
      fragment.append(source.slice(offset, match.index), span);
      offset = match.index + match[0].length;
    }

    fragment.append(source.slice(offset));
    code.replaceChildren(fragment);
  }
})();
