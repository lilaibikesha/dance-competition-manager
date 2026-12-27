// Turns the C++ results into words and tables. Both pages use this.
// It does no scoring. It only describes what the C++ code worked out.

const ordinal = (n) => n + (['th', 'st', 'nd', 'rd'][n] || 'th'); // Good up to 20th.
const list = (items) => (items.length < 2 ? items.join('') : items.slice(0, -1).join(', ') + ' and ' + items[items.length - 1]);
const show = (place) => (Number.isInteger(place) ? ordinal(place) : 'tied (' + place + ')');
const orBetter = (place) => (place === 1 ? '1st' : ordinal(place) + ' or better');

// "145 had 7 judges, 167 had 6 judges"
const each = (couples, values, word) => couples.map((c, i) => c.number + ' had ' + values[i] + word).join(', ');

// Says in words how one dance was decided.
function explain(couples) {
  const judges = couples[0].marks.length;
  const lines = [];
  for (let step = 1; step <= couples.length; step++) {
    const group = couples.filter((c) => c.majorityAt === step);
    if (group.length) lines.push(group.length === 1 ? explainOne(group[0], judges) : explainGroup(group, step));
  }
  return '<ol>' + lines.map((line) => '<li>' + line + '</li>').join('') + '</ol>';
}

function explainOne(couple, judges) {
  const step = couple.majorityAt;
  return '<b>' + couple.number + '</b> is ' + show(couple.place) + '. ' + couple.counts[step - 1] + ' of ' + judges +
    ' judges had it ' + orBetter(step) + ', which is a majority.';
}

function explainGroup(group, step) {
  const counts = group.map((c) => c.counts[step - 1]);
  let text = '<b>' + list(group.map((c) => c.number)) + '</b> each had a majority at ' + orBetter(step) + ': ' + each(group, counts, ' judges') + '.';
  if (new Set(counts).size > 1) text += ' The bigger majority goes first.';

  for (const count of new Set(counts)) {
    const level = group.filter((c) => c.counts[step - 1] === count);
    if (level.length < 2) continue;
    text += ' ' + list(level.map((c) => c.number)) + ' are level on ' + count + ', so those marks are added up and the lower sum goes first: ' +
      each(level, level.map((c) => c.sums[step - 1]), '') + '.';

    const tied = level.filter((c) => c.tied);
    const later = Math.max(...level.map((c) => c.decidedAt));
    if (tied.length) {
      text += ' ' + list(tied.map((c) => c.number)) + ' are equal all the way down, so they share the place.';
    } else if (later > step) {
      const close = level.filter((c) => c.decidedAt === later);
      const laterCounts = close.map((c) => c.counts[later - 1]);
      text += ' Still level, so look further down: at ' + orBetter(later) + ', ' + each(close, laterCounts, ' judges');
      if (new Set(laterCounts).size < close.length) text += ', and those marks add up to ' + close.map((c) => c.sums[later - 1] + ' for ' + c.number).join(' and ');
      text += '.';
    }
  }
  return text + ' That gives ' + list(group.map((c) => c.number + ' ' + show(c.place))) + '.';
}

// The full table of marks for one dance. `yourJudge` is the judge you replaced, if there is one.
function sheet(result, couples, yourJudge) {
  const you = (judge) => (judge === yourJudge ? ' class="you"' : '');
  const steps = couples.map((_, i) => i + 1);
  const head = result.judges.map((j) => '<th' + you(j) + '>' + (j === yourJudge ? 'You' : j) + '</th>').join('') +
    steps.map((s) => '<th' + (s === 1 ? ' class="cut">1st' : '>1 to ' + s) + '</th>').join('');
  const rows = couples.map((c) => '<tr><th scope="row">' + c.number + '</th>' +
    c.marks.map((mark, i) => '<td' + you(result.judges[i]) + '>' + mark + '</td>').join('') +
    c.counts.map((count, i) => '<td class="' + (i === 0 ? 'cut ' : '') + (count >= result.majority ? 'hit' : '') + '">' + (i < c.decidedAt ? count || '-' : '') + '</td>').join('') +
    '<td class="cut big">' + show(c.place) + '</td></tr>');
  return '<div class="scroll" tabindex="0" role="region" aria-label="Marks"><table class="sheet"><thead><tr><th>Couple</th>' + head +
    '<th class="cut">Place</th></tr></thead><tbody>' + rows.join('') + '</tbody></table></div>';
}
