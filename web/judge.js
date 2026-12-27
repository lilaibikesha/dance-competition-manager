// The "Judge the final" page: plays the clips, takes your marks, and shows the results.
// It does no scoring. The C++ code (scorer.js and scorer.wasm) works out every place.

// ---------- The final ----------
const VIDEO = 'NgOlFT7ZpkQ';
const DATA_FILE = 'american-star-ball-2026.txt';
const YOUR_JUDGE = '7'; // The only seat that could change the winner of every dance.
const COUPLES = [
  { id: 106, dress: 'lilac', color: '#c9b5ec' },
  { id: 143, dress: 'red', color: '#d3263a' },
  { id: 145, dress: 'pink', color: '#f6b6c8' },
  { id: 146, dress: 'dark brown', color: '#4a342c' },
  { id: 167, dress: 'black and white', color: 'repeating-linear-gradient(115deg, #111 0 4px, #fff 4px 8px)' },
  { id: 173, dress: 'white', color: '#fff' },
];
// Where each 10-second clip starts in the video, in seconds.
const DANCES = [
  { name: 'Waltz', clips: [420, 488, 440] },
  { name: 'Tango', clips: [556, 584, 606] },
  { name: 'Viennese Waltz', clips: [706, 664, 690] },
  { name: 'Foxtrot', clips: [844, 786, 826] },
  { name: 'Quickstep', clips: [1002, 1030, 1052] },
];

const $ = (id) => document.getElementById(id);

// ---------- The C++ code ----------
let scorer; // Has scoreText(), which is a C++ function. See src/web.cpp.
let real; // The real result, with the real marks.

function score(text) {
  const result = scorer.scoreText(text);
  if (result.error) throw new Error(result.error);
  return result;
}

async function load() {
  scorer = await createScorer();
  const response = await fetch(DATA_FILE);
  if (!response.ok) throw new Error('Could not load ' + DATA_FILE);
  real = score(await response.text());
  $('go').disabled = false;
}
load().catch((error) => {
  console.error(error);
  $('problem').hidden = false;
  $('problem').textContent = "The scoring didn't load. Please refresh the page.";
});

// Writes the final as text again, with your marks in place of judge 7's.
function scoreWithYourMarks() {
  const seat = real.judges.indexOf(YOUR_JUDGE);
  const lines = ['title ' + real.title, 'judges ' + real.judges.join(' ')];
  real.dances.forEach((dance, i) => {
    lines.push('dance ' + dance.name);
    for (const couple of dance.couples) {
      const marks = [...couple.marks];
      marks[seat] = yourMarks[i][couple.number];
      lines.push(couple.number + ' ' + marks.join(' '));
    }
  });
  return score(lines.join('\n'));
}

// ---------- Judging ----------
const CLIP = 10;
let dance = 0, clip = 0, order = [], open = false;
const yourMarks = []; // yourMarks[dance] = { couple number: place }

function showDance() {
  const d = DANCES[dance];
  clip = 0; order = []; open = false;
  $('dance').textContent = d.name;
  $('count').textContent = 'Dance ' + (dance + 1) + ' of ' + DANCES.length;
  $('done').textContent = dance < DANCES.length - 1 ? 'Next: ' + DANCES[dance + 1].name : 'See the results';
  drawCard();
  play();
  $('dance').focus();
}

function drawCard() {
  $('hint').textContent = !open ? 'Find the couples by dress. You can score after the clip. Missed someone? Play another 10 seconds.'
    : order.length < COUPLES.length ? 'Tap your ' + ordinal(order.length + 1) + ' place.'
    : 'All six placed. Tap a couple to change it.';
  $('card').innerHTML = COUPLES.map((c) => {
    const place = order.indexOf(c.id) + 1;
    return '<li><button data-id="' + c.id + '" class="' + (place ? 'on' : '') + '"' + (open ? '' : ' disabled') + ' aria-label="Couple ' + c.id + ', ' + c.dress + (place ? ', ' + ordinal(place) : ', not placed') + '">' +
      '<span class="dress" style="background:' + c.color + '"></span><b>' + c.id + '</b><span class="muted">' + c.dress + '</span>' +
      '<span class="place">' + (place ? ordinal(place) : '') + '</span></button></li>';
  }).join('');
  $('done').disabled = order.length < COUPLES.length;
  $('clear').hidden = !order.length;
}

function openCard() {
  if (open) return;
  open = true;
  drawCard();
}

$('card').onclick = (e) => {
  const b = e.target.closest('button');
  if (!b) return;
  const id = +b.dataset.id;
  order = order.includes(id) ? order.filter((x) => x !== id) : [...order, id];
  drawCard();
  $('card').querySelector('[data-id="' + id + '"]').focus();
};
$('clear').onclick = () => { order = []; drawCard(); };
$('skip').onclick = (e) => { e.preventDefault(); openCard(); };
$('again').onclick = () => play();
$('more').onclick = () => { clip = (clip + 1) % DANCES[dance].clips.length; play(); };
$('done').onclick = () => {
  yourMarks[dance] = Object.fromEntries(order.map((id, i) => [id, i + 1]));
  dance++;
  if (dance < DANCES.length) showDance(); else showResults();
};
$('go').onclick = () => {
  $('start').hidden = true;
  $('judge').hidden = false;
  showDance();
};

// ---------- Video ----------
let player, ready = false, playing = false, arrived = false;
window.onYouTubeIframeAPIReady = () => {
  player = new YT.Player('player', {
    videoId: VIDEO,
    playerVars: { rel: 0, playsinline: 1 },
    events: {
      onReady: () => { ready = true; if (!$('judge').hidden) play(); },
      onError: () => { playing = false; $('trouble').textContent = 'YouTube won\'t play the video here.'; },
    },
  });
};
const api = document.createElement('script');
api.src = 'https://www.youtube.com/iframe_api';
document.head.append(api);

function play() {
  const start = DANCES[dance].clips[clip];
  $('yt').href = 'https://www.youtube.com/watch?v=' + VIDEO + '&t=' + start + 's';
  $('fill').style.width = 0;
  if (!ready) return;
  playing = true; arrived = false;
  player.seekTo(start, true);
  player.playVideo();
}

// Checks the video ten times a second and stops it when the clip is over.
setInterval(() => {
  if (!playing || !ready) return;
  const past = player.getCurrentTime() - DANCES[dance].clips[clip];
  if (past >= -0.5 && past < 3) arrived = true;
  if (!arrived) return; // still jumping to the clip
  $('fill').style.width = Math.max(0, Math.min(100, (past / CLIP) * 100)) + '%';
  if (past >= CLIP) { playing = false; player.pauseVideo(); openCard(); }
}, 100);

// ---------- Results ----------
const winners = (couples) => couples.filter((c) => c.place === couples[0].place).map((c) => c.number); // Best first.
const find = (couples, number) => couples.find((c) => c.number === number);
const dress = (number) => '<span class="dress" style="background:' + COUPLES.find((c) => c.id === number).color + '"></span> ' + number;

// Couples with the same total need a tie-break. Says how each one went.
function explainTotals(places) {
  let text = '';
  for (const total of new Set(places.map((c) => c.total))) {
    const same = places.filter((c) => c.total === total);
    if (same.length < 2) continue;
    const place = Math.floor(same[0].place);
    const dances = same.map((c) => c.dancePlaces.filter((p) => p <= place).length);
    text += '<p>' + list(same.map((c) => c.number)) + ' have the same total, ' + total + '. The tie-break is who has more dances at ' + orBetter(place) + ': ' +
      each(same, dances, '') + '.' +
      (same[0].decidedBy === 'all marks' ? ' Still level, so the marks from all five dances were compared the same way as in a single dance.' : '') +
      (same[0].decidedBy === 'tie' ? ' They were equal on the marks from all five dances too, so they share the place.' : '') + '</p>';
  }
  return text;
}

// Finds the judges whose marks were closest to yours.
function closestJudges() {
  const gaps = real.judges.map((judge, j) => judge === YOUR_JUDGE ? Infinity
    : real.dances.reduce((sum, d, i) => sum + d.couples.reduce((s, c) => s + Math.abs(c.marks[j] - yourMarks[i][c.number]), 0), 0));
  return real.judges.filter((_, j) => gaps[j] === Math.min(...gaps));
}

// The couples you liked best over the five dances.
function yourFavorites() {
  const totals = COUPLES.map((c) => yourMarks.reduce((sum, marks) => sum + marks[c.id], 0));
  return COUPLES.filter((_, i) => totals[i] === Math.min(...totals)).map((c) => c.id);
}

// Lists the places that your marks moved, compared with the real result.
function changedPlaces(result) {
  return result.dances.map((d, i) => {
    const moved = d.couples.filter((c) => c.place !== find(real.dances[i].couples, c.number).place);
    return moved.length ? '<li><b>' + d.name + ':</b> ' +
      moved.map((c) => c.number + ' is ' + show(c.place) + ', was ' + show(find(real.dances[i].couples, c.number).place)).join('; ') + '.</li>' : '';
  }).join('');
}

function showResults() {
  if (ready) player.pauseVideo();
  playing = false;

  const result = scoreWithYourMarks();
  const top = winners(result.places), realTop = winners(real.places);
  const favorites = yourFavorites(), closest = closestJudges(), changes = changedPlaces(result);
  const sameWinner = String(top) === String(realTop);

  $('results').innerHTML =
    '<h1 tabindex="-1">' + (top.length > 1 ? 'Couples ' + list(top) + ' tie for the win' : 'Couple ' + top[0] + ' wins the final') + '</h1>' +
    '<p>' + (String(favorites) === String(top) ? 'That was your favorite too.' : 'Across the five dances, your favorite was ' + list(favorites) + '.') +
    ' You judged most like ' + (closest.length > 1 ? 'judges ' : 'judge ') + list(closest) + '.</p>' +
    '<div class="scroll" tabindex="0" role="region" aria-label="Final result"><table><thead><tr><th>Couple</th>' +
    result.dances.map((d) => '<th>' + d.name + '</th>').join('') + '<th>Total</th><th>Place</th><th>Real result</th></tr></thead><tbody>' +
    result.places.map((c) => '<tr><th scope="row">' + dress(c.number) + '</th>' + c.dancePlaces.map((p) => '<td>' + p + '</td>').join('') +
      '<td>' + c.total + '</td><td class="big">' + show(c.place) + '</td><td class="muted">' + show(find(real.places, c.number).place) + '</td></tr>').join('') +
    '</tbody></table></div>' +
    '<p style="margin-top:.8rem">Each couple\'s five places are added up. The lowest total wins.</p>' + explainTotals(result.places) +
    '<h2>What your marks changed</h2>' +
    (!changes ? '<p>No places moved. The panel would have reached the same result with judge 7\'s real marks.</p>'
      : '<p>' + (sameWinner ? 'The overall winner stayed the same, but some places moved:' : 'You changed the winner. With judge 7\'s real marks it was ' + list(realTop) + '.') + '</p><ul class="changes">' + changes + '</ul>') +
    '<h2>How each dance was decided</h2>' +
    '<p>A couple needs a majority, ' + result.majority + ' of ' + result.judges.length + ' judges. First count who has ' + result.majority + ' judges placing them 1st. Then count 1st or 2nd, and so on down.</p>' +
    result.dances.map((d, i) => '<details' + (i === 0 ? ' open' : '') + '><summary>' + d.name + ' <span>won by ' + list(winners(d.couples)) + '</span></summary><div>' +
      explain(d.couples) + sheet(result, d.couples, YOUR_JUDGE) + '</div></details>').join('') +
    '<div class="bar" style="margin-top:1.6rem"><button class="main" id="restart">Judge it again</button></div>' +
    '<p class="small muted" style="margin-top:2rem">Open Professional Ballroom Final, American Star Ball 2026. Marks from <a href="https://ndcapremier.com">NDCA Premier</a>. Video by <a href="https://www.youtube.com/watch?v=' + VIDEO + '">TrueView Media</a>. A ten-second clip shows far less than the judges saw. The scoring is C++ that runs in your browser: <a href="https://github.com/lilaibikesha/dance-competition-manager">see the code</a>.</p>';

  $('judge').hidden = true;
  $('results').hidden = false;
  scrollTo(0, 0);
  $('results').querySelector('h1').focus();
  $('restart').onclick = () => {
    dance = 0;
    yourMarks.length = 0;
    $('results').hidden = true;
    $('judge').hidden = false;
    showDance();
  };
}
