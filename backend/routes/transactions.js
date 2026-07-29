const express = require('express');
const router = express.Router();
const transactions = require('../models/transactionmodel');

const account = require('../models/accountmodel');

const authenticateToken = require('../middleware/auth'); 



router.get('/balance', (req, res) => {
  console.log('req.user:', req.user);

  if (!req.user || !req.user.cardNumber) {
    return res.status(401).json({ error: 'Unauthorized: missing cardNumber' });
  }

  const cardNumber = req.user.cardNumber;

  transactions.getBalance(cardNumber, (err, balance) => {
    if (err) return res.status(500).json({ error: 'Database error' });
    if (balance === null) return res.status(404).json({ error: 'Account not found' });

    res.json({ balance });
  });
});

router.get('/history', authenticateToken, (req, res) => {
    const cardNumber = req.user.cardNumber;  // payloadista
    if (!cardNumber) return res.status(401).json({ error: 'Unauthorized' });

    transactions.getAllTransactions(cardNumber, (err, results) => {
        if (err) return res.status(500).json({ error: 'Database error' });
        res.json(results);
    });
});


// testi tilitapahtuma koodille
// muuta cardNumberiksi myöhemmin
router.post('/newtransaction', authenticateToken, (req, res) => {
   const cardNumber = req.user.cardNumber;
   const { amount, type } = req.body;

   if (!amount || !type)
       return res.status(400).json({ error: 'amount/type puuttuu' });

   if (!['pano', 'otto', 'siirto','maksu'].includes(type)) 
       return res.status(400).json({ error: 'Invalid transaction type' });

   transactions.newTransaction(Number(cardNumber), amount, type, (err, result) => {
       if (err) return res.status(400).json({ error: err.message });
       res.json(result);
   });
});



/*
router.post('/deposit', (req, res) => {
    const { amount } = req.body;
    const accountId = req.user.accountId; // or derive from cardNumber

    transactions.depositmoney(accountId, amount, (err, result) => {
        if (err) return res.status(500).json({ error: err.message });
        res.json(result);
    });
});

router.post('/withdraw', (req, res) => {
    const { amount } = req.body;
    const accountId = req.user.accountId;

    transactions.withdrawmoney(accountId, amount, (err, result) => {
        if (err) return res.status(400).json({ error: err.message });
        res.json(result);
    });
});
*/

module.exports = router;