const db = require('../database');

const account = {
  // tilin saldo
  getBalance: function(accountId, callback) {
    return db.query(
      'SELECT Balance FROM Account WHERE idAccount = ?',
      [accountId],
      callback
    )
  }
}

module.exports = account;

// mitä muuta tänne
