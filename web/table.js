// The home page: a table where you type in marks.
// It checks for empty boxes. The C++ code checks the marks and does all the scoring.

const JUDGES = ['A', 'B', 'C', 'D', 'E'];
const MOST_COUPLES = 12;
const EXAMPLE = [
  { number: '101', marks: ['1', '1', '2', '1', '3'] },
  { number: '102', marks: ['2', '3', '1', '2', '2'] },
  { number: '103', marks: ['3', '2', '3', '3', '1'] },
];

const $ = (id) => document.getElementById(id);
let scorer; // Has scoreText(), which is a C++ function. See src/web.cpp.
let couples; // What is in the table now.

// ---------- The table ----------
function drawTable() {
  $('judges').innerHTML = '<th>Couple</th>' + JUDGES.map((judge) => '<th>' + judge + '</th>').join('') + '<th></th>';
  $('couples').innerHTML = couples.map((couple, row) => {
    const name = 'couple ' + (couple.number || 'in row ' + (row + 1));
    return '<tr><td><input class="number" inputmode="numeric" maxlength="4" data-row="' + row + '" value="' + couple.number + '" aria-label="Couple number, row ' + (row + 1) + '"></td>' +
      couple.marks.map((mark, judge) => '<td><input inputmode="numeric" maxlength="2" data-row="' + row + '" data-judge="' + judge + '" value="' + mark + '" aria-label="Judge ' + JUDGES[judge] + ', ' + name + '"></td>').join('') +
      '<td><button type="button" data-remove="' + row + '" aria-label="Remove ' + name + '"' + (couples.length === 1 ? ' disabled' : '') + '>×</button></td></tr>';
  }).join('');
  $('add').disabled = couples.length >= MOST_COUPLES;
}

// The old results are wrong as soon as something changes, so hide them.
function clearResults() {
  $('output').hidden = true;
  $('message').hidden = true;
  document.querySelectorAll('[aria-invalid]').forEach((box) => box.removeAttribute('aria-invalid'));
}

function reset() {
  couples = structuredClone(EXAMPLE);
  clearResults();
  drawTable();
}

// Save every change. Only digits are allowed.
$('couples').oninput = (event) => {
  const box = event.target;
  box.value = box.value.replace(/\D/g, '');
  const couple = couples[box.dataset.row];
  if (box.dataset.judge) couple.marks[box.dataset.judge] = box.value;
  else couple.number = box.value;
  clearResults();
};

$('couples').onclick = (event) => {
  const row = event.target.dataset.remove;
  if (row === undefined) return;
  couples.splice(row, 1);
  clearResults();
  drawTable();
  $('add').focus();
};

$('add').onclick = () => {
  const highest = Math.max(...couples.map((couple) => Number(couple.number)));
  couples.push({ number: String(highest + 1).slice(0, 4), marks: JUDGES.map(() => '') });
  clearResults();
  drawTable();
  $('couples').lastElementChild.querySelector('[data-judge]').focus(); // The new couple's first mark.
};

$('reset').onclick = reset;

// ---------- Calculate ----------
function showMessage(text) {
  $('message').textContent = text;
  $('message').hidden = false;
}

// Marks the empty boxes in red. Returns a message, or an empty string if nothing is missing.
function findMissing() {
  const empty = [...$('couples').querySelectorAll('input')].filter((box) => box.value === '');
  empty.forEach((box) => box.setAttribute('aria-invalid', 'true'));
  if (!empty.length) return '';
  empty[0].focus();

  if (couples.some((couple) => couple.number === '')) return 'Every couple needs a number.';
  const missing = couples.filter((couple) => couple.marks.includes('')).map((couple) => {
    const judges = JUDGES.filter((_, i) => couple.marks[i] === '');
    return 'Couple ' + couple.number + ' is missing a mark from ' + (judges.length > 1 ? 'judges ' : 'judge ') + list(judges) + '.';
  });
  return missing.join(' ');
}

$('form').onsubmit = (event) => {
  event.preventDefault();
  clearResults();

  const missing = findMissing();
  if (missing) return showMessage(missing);

  // Write the table as text, the same way as the files in data/.
  const text = 'judges ' + JUDGES.join(' ') + '\ndance Results\n' +
    couples.map((couple) => couple.number + ' ' + couple.marks.join(' ')).join('\n');
  const result = scorer.scoreText(text);

  if (result.error) {
    // Messages start with "Line 3: " or "Results: ". That helps with files, but not here.
    const message = result.error.replace(/^(Line \d+|Results): /, '');
    return showMessage(message[0].toUpperCase() + message.slice(1));
  }
  showResults(result);
};

function showResults(result) {
  const placed = result.dances[0].couples;

  // Couples that are equal on every rule share a place, such as 1.5 for a tie for 1st and 2nd.
  const ties = [...new Set(placed.filter((c) => c.tied).map((c) => c.place))].map((place) => {
    const tied = placed.filter((c) => c.place === place);
    const first = place - (tied.length - 1) / 2;
    return '<p class="tie"><b>Tie:</b> couples ' + list(tied.map((c) => c.number)) + ' are equal on every rule, so they share places ' +
      list(tied.map((_, i) => first + i)) + '. Each gets ' + place + '.</p>';
  });

  $('output').innerHTML = '<h2>Results</h2>' + ties.join('') +
    '<ol class="places">' + placed.map((c) => '<li><b>' + show(c.place) + (c.tied && Number.isInteger(c.place) ? ' (tie)' : '') + '</b> Couple ' + c.number + '</li>').join('') + '</ol>' +
    '<h2>Why</h2>' + explain(placed) + sheet(result, placed);
  $('output').hidden = false;
  $('output').focus({ preventScroll: true });
  $('output').scrollIntoView();
}

// ---------- Start ----------
reset();
createScorer().then((loaded) => {
  scorer = loaded;
  $('calculate').disabled = false;
}).catch((error) => {
  console.error(error);
  showMessage("The scoring didn't load. Please refresh the page.");
});
