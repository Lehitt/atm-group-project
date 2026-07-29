const db = require('../database'); 

const transactions = {
 
    // näyttää tilin kaikki transactionit
  getAllTransactions: function(idCard, callback) {
    return db.query(
        `SELECT idTransaction, Date, Amount, Type
         FROM Transaction
         WHERE Card_idCard = ?
         ORDER BY Date DESC
         LIMIT 10`,
        [idCard],
        callback
    );
},

// testi koodi tilitapahtumille 
newTransaction: function(cardNumber, amount, type, callback) {

  const multiplier = (type === 'pano') ? 1 : -1;

  db.getConnection((err, connection) => {
    if (err) return callback(err);

    connection.beginTransaction(err => {
      if (err) {
        connection.release();
        return callback(err);
      }


      // If withdrawal, check balance first
      if (type === 'otto') {

  const balanceCheckSql = `
  SELECT 
    a.Balance, 
    a.\`Account.AccountType\` AS AccountType
  FROM Account a
  JOIN Card c ON a.idAccount = c.idAccount
  WHERE c.idCard = ?
`;

  connection.query(balanceCheckSql, [cardNumber], (err, results) => {

    if (err) return connection.rollback(() => {
      connection.release();
      callback(err);
    });

    if (!results.length) return connection.rollback(() => {
      connection.release();
      callback(new Error('Tiliä ei löytynyt'));
    });

    const balance = results[0].Balance;
    const accountType = results[0].AccountType;

    // 🔐 Only block if NOT credit AND insufficient funds
    if (accountType.toLowerCase() !== 'credit' && balance < amount) {
      return connection.rollback(() => {
        connection.release();
        callback(new Error('Saldo ei riitä'));
      });
    }

    proceed();
  });

} else {
  proceed();
}

      function proceed() {
        // päivittää tilin saldon
        const updateSql = `
          UPDATE Account a
          JOIN Card c ON a.idAccount = c.idAccount
          SET a.Balance = a.Balance + (? * ?)
          WHERE c.idCard = ?
        `;
        connection.query(updateSql, [amount, multiplier, cardNumber], (err) => {
          if (err) return connection.rollback(() => {
            connection.release();
            callback(err);
          });

          // insertti, joka lisää tapahtuman tilitapahtumiin, not null sarakkeet myös vaativat arvon
          const insertSql = `
            INSERT INTO Transaction
            (Date, Amount, Type, Account_idAccount, Account_Customer_idCustomer, Account_Card_idCard,
             Card_idCard, Card_Customer_idCustomer)
            SELECT
              NOW(),
              ?,
              ?,
              a.idAccount,
              a.Customer_idCustomer,
              c.idCard,
              c.idCard,
              c.Customer_idCustomer
            FROM Card c
            JOIN Account a ON a.idAccount = c.idAccount
            WHERE c.idCard = ?;
          `;
          connection.query(insertSql, [amount, type, cardNumber], (err) => {
            if (err) return connection.rollback(() => {
              connection.release();
              callback(err);
            });

            // Commit transaction
            connection.commit(err => {
              if (err) return connection.rollback(() => {
                connection.release();
                callback(err);
              });
              connection.release();
              callback(null, { message: 'Transaktio tehty' });
            });
          });
        });

      }
    });
  });
},



getBalance: function(cardNumber, callback) {
  const query = `
    SELECT a.Balance
    FROM Card ca
    JOIN Account a ON a.idAccount = ca.idAccount
    WHERE ca.idCard = ?
  `;
  db.query(query, [cardNumber], (err, results) => {
    if (err) return callback(err, null);
    if (!results.length) return callback(null, null);
    callback(null, results[0].Balance);
  });
}
};

module.exports = transactions;