const express = require('express');
const router = express.Router();
const db = require('../database'); //

// Nostaminen (Withdraw)
router.post('/withdrawmoney/:id/:amount', function(request, response) {
  const id_card = request.params.id;
  const amount = parseFloat(request.params.amount);

  // 1. Päivitetään saldo card-tauluun
  // Varmistetaan, että balance >= amount, jotta tili ei mene miinukselle
  db.query(
    'UPDATE card SET balance = balance - ? WHERE id_card = ? AND balance >= ?',
    [amount, id_card, amount],
    function(err, result) {
      if (err) return response.status(500).json({ success: false, message: "Tietokantavirhe" });
      
      if (result.affectedRows === 0) {
        return response.status(400).json({ success: false, message: "Ei katetta tai korttia ei löydy" });
      }

      // 2. Lisätään tapahtuma transactions-tauluun
      db.query(
        'INSERT INTO transactions (id_card, transaction_date, event, amount) VALUES (?, NOW(), "Withdraw", ?)',
        [id_card, -amount],
        function(transErr) {
          if (transErr) return response.status(500).json({ success: false, message: "Tapahtuman kirjaus epäonnistui" });
          response.json({ success: true, message: "Nosto onnistui" });
        }
      );
    }
  );
});

// Tallettaminen (Deposit)
router.post('/depositmoney/:id/:amount', function(request, response) {
  const id_card = request.params.id;
  const amount = parseFloat(request.params.amount);

  db.query(
    'UPDATE card SET balance = balance + ? WHERE id_card = ?',
    [amount, id_card],
    function(err, result) {
      if (err) return response.status(500).json({ error: "Tietokantavirhe" });
      
      db.query(
        'INSERT INTO transactions (id_card, transaction_date, event, amount) VALUES (?, NOW(), "Deposit", ?)',
        [id_card, amount],
        function() {
          response.json({ success: true });
        }
      );
    }
  );
});

module.exports = router;