# Plain-language rules and banned AI vocabulary

The English list comes from [Wikipedia:Signs of AI writing](https://en.wikipedia.org/wiki/Wikipedia:Signs_of_AI_writing),
section "High density of 'AI vocabulary' words" (read on 2026-12-17).
Wikipedia calls these "words to watch": they are signs, not proof, and the
page is advice rather than policy. This repository makes its warning list a
hard drafting rule for agent-written prose.

## Hard ban

In new or edited prose written by an agent (documentation, profiles, messages,
reports, summaries, explanations, comments and docstrings), do not use
the following as your own wording. The ban includes capitalised forms,
inflections and derived forms.

- `additionally` at the start of a sentence; `deep dive`; `delve`
- `align with`; `boast` meaning "have"; `bolster`
- `crucial`; `pivotal`; `valuable`; `vibrant`
- `emphasize`; `highlight` as a verb; `underscore` as a verb; `showcase`
- `enhance`; `foster`; `garner`; `interplay`
- `enduring`; `intricate`; `intricacy`; `meticulous`; `meticulously`
- `landscape` as an abstract noun; `tapestry` as an abstract noun; `testament`
- `robust`

The same page also records these for later model periods: `key`, `leverage`,
`multifaceted`, `prioritize`, `quietly`, `steady`, `universally`, `challenge`,
`clearer`, `dependable`, `echoed`, `matters`, `practical`. Treat them as
banned as well.

The list is a floor, not a full dictionary of templated speech. State the
fact. Do not replace a banned word with a more elaborate synonym.

## Exceptions

- Keep verbatim quotations, job titles, proper names and exact source wording
  as they are. Do not edit supplied documents or quotations to fit this rule.
- If a required term of art or product name uses one of the words, keep the
  exact term; do not also use it for general emphasis. Rewrite everything
  around that term in plain words.
- Preserve required template headings, field labels and standard phrases.
  Keep code identifiers, API names, commands, paths, URLs, configuration keys
  and literal strings required by a program or test. The vocabulary ban does
  not change artifact formats, navigation or software behaviour.
- The ban applies to new or edited agent-written prose. It does not authorize
  a style-only rewrite of old records or generated files.
- Do not translate a banned English word literally into Russian or Polish as
  a substitute for plain speech.

## Plain-language checks

- Give the fact: names, numbers, dates and actions. Cut claims that could fit
  almost any employer.
- Use ordinary verbs and "is", "are", "has" and "did". Avoid paired
  constructions such as "not X, but Y" and "not only X, but also Y".
- Avoid template transitions and closers: "Additionally", "Moreover",
  "Furthermore", "In conclusion", "Overall", "It is worth noting".
- Avoid three-part flourishes ("X, Y and Z") that exist for rhythm rather than
  meaning.
- Use plain punctuation. Avoid repeated em dashes and decorative bold inside
  a personal message.
- Preserve factual uncertainty, approximate figures and conditional commitments
  from the source evidence, such as an estimated date or tentative
  commitment. Do not turn them into promises. If an unsupported claim cannot
  be used, omit it or ask about it and explain the gap to the user outside
  the draft. Avoid stock disclaimers such as "based on available information".
- Do not invent authority ("experts say", "industry reports") unless a named
  source is relevant and recorded.

## Russian and Polish drafts

For Russian, the [Russian Wikipedia advice page](https://ru.wikipedia.org/wiki/%D0%92%D0%B8%D0%BA%D0%B8%D0%BF%D0%B5%D0%B4%D0%B8%D1%8F:%D0%9F%D1%80%D0%B8%D0%B7%D0%BD%D0%B0%D0%BA%D0%B8_%D1%81%D0%B3%D0%B5%D0%BD%D0%B5%D1%80%D0%B8%D1%80%D0%BE%D0%B2%D0%B0%D0%BD%D0%BD%D0%BE%D1%81%D1%82%D0%B8_%D1%82%D0%B5%D0%BA%D1%81%D1%82%D0%B0)
lists its own phrase markers (read on 2026-12-17). Treat these as banned when
they are used as evaluation or filler:

`играет важную, значительную или ключевую роль`, `подчёркивает важность`,
`символизирует устойчивое влияние`, `ключевой или поворотный момент`,
`неизгладимый след`, `богатый, яркий, разнообразный`, `может похвастаться`,
`вековое наследие`, `в самом сердце`, `важно, критично или необходимо отметить`,
`стоит отметить`, `вкратце`, `в заключение`, `в целом`, `подводя итог`,
`сталкивается с рядом проблем`, `перспективы на будущее`, `демонстрирует`,
`содействует`, `отражает`, `соответствует`, `обеспечивает`.

For Polish, use the same plain-language checks. Do not translate the English
or Russian list literally.

## Editorial judgement

- These are the owner's editing requirements, not a test of who wrote a text.
  Do not claim that a text is human-written, AI-free or certain to pass a detector.
- Preserve the author's meaning, voice, degree of certainty and chosen format,
  including tables. Change structure when the audience or an actual readability
  problem warrants it; do not impose a universal paragraph, list or sentence size.
- Write for the reader's question and use only the space needed to answer it.
  Keep a useful explanation; remove repeated conclusions, generic introductions,
  unsupported praise and empty claims of importance.
- Respect the artifact's source boundary. Do not add facts, numbers, outcomes,
  qualifications or source attributions merely to make the prose persuasive.
  Keep examples and hypothetical scenarios distinct from established facts.
- Use lists and headings when they help navigation or comparison. Do not turn
  every paragraph into bullets or add decorative bold, emoji or badges by default.
- Keep editing notes, template instructions and commentary to the user outside
  the finished text. Follow required templates and retain their required labels.
- In code comments and docstrings, explain behaviour, constraints or reasons
  where that helps the reader. Preserve technical accuracy and required names.
- Read words in context. The vocabulary ban with its exceptions is not a request
  for blind search-and-replace. Keep literal technical meanings and exact wording
  protected by the exceptions; rewrite unsupported emphasis in plain words.
- Keep necessary medical, legal, financial and technical warnings, evidence
  limitations and uncertainty. A style edit must not change the facts or remove
  information the reader needs to act safely.
- Follow the requested language and the document's spelling conventions. Prefer
  natural phrasing over a literal translation of stock English expressions.

## Check before returning text

Read the draft again and apply the ban with all exceptions above. Preserve
quotations, names, titles, required terms and artifact wording covered by those
exceptions. Drafting does not authorize sending or publishing the text.
