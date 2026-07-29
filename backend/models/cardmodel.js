const db = require('../database');

const card = {
getById: function(id, callback) {
    // Tehdään kysely idCard ja accountType kohtaan
    return db.query(
      'SELECT Card.idCard, Account.`Account.AccountType` ' +
      'FROM Card ' +
      'JOIN Account ON Card.idAccount = Account.idAccount ' +
      'WHERE Card.idCard = ?', 
      [id], 
      callback
 );
 }
};
module.exports = card;