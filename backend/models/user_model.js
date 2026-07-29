const db = require('../database');

const user = {
  checkPin: function (cardNumber, callback) {
    return db.query(
      'SELECT PinCode AS pin FROM Card WHERE idCard = ?',
      [cardNumber],
      callback
    );
  }
};

module.exports = user;