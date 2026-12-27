// Checks that the C++ code still works after it is compiled for the browser.
// Run it with: node tests/test_web.js
const assert = require('assert');
const fs = require('fs');
const path = require('path');

const web = path.join(__dirname, '..', 'web');
const createScorer = require(path.join(web, 'scorer.js'));

createScorer().then((scorer) => {
  const order = (result) => result.places.map((couple) => couple.number);
  const start = 'judges A B C D E\ndance Waltz\n';

  // The example on the home page.
  const example = scorer.scoreText(start + '101 1 1 2 1 3\n102 2 3 1 2 2\n103 3 2 3 3 1\n');
  assert.deepStrictEqual(order(example), [101, 102, 103]);

  // A tie.
  const tie = scorer.scoreText(start + '201 1 1 2 2 3\n202 2 2 1 3 1\n203 3 3 3 1 2\n');
  assert.deepStrictEqual(tie.places.map((couple) => couple.place), [1.5, 1.5, 3]);
  assert.strictEqual(tie.dances[0].couples[0].tied, true);

  // Bad marks give a message, not a crash.
  assert.match(scorer.scoreText(start + '101 1 1 1 1\n').error, /4 marks/);

  // A real final with five dances, in its official order.
  const real = scorer.scoreText(fs.readFileSync(path.join(web, 'american-star-ball-2026.txt'), 'utf8'));
  assert.deepStrictEqual(order(real), [167, 145, 146, 173, 143, 106]);

  console.log('The web version works.');
});
