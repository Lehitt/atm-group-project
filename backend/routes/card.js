var express = require('express');
var router = express.Router();
// Nousu yksi taso ylös (..) ja meno models-kansioon
const card = require('../models/cardmodel'); 

// Haetaan kortti ID:n perusteella
// Testaa Postmanilla: GET http://localhost:3001/card/1
router.get('/:id', function(req, res) {
    card.getById(req.params.id, function(err, dbResult) {
        if (err) {
            res.status(500).json(err);
        } else {
            // SQL-haku palauttaa listan, otetaan sieltä ensimmäinen
            if (dbResult.length > 0) {
                res.json(dbResult[0]); 
            } else {
                res.status(404).json({status: "Korttia ei löytynyt"});
            }
        }
    });
});

module.exports = router;