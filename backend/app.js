require('dotenv').config();
var express = require('express');
var path = require('path');
var cookieParser = require('cookie-parser');
var logger = require('morgan');

const authenticateToken = require('./middleware/auth');

var indexRouter = require('./routes/index');
var usersRouter = require('./routes/users');
var loginRouter = require('./routes/login');
const transactionsRouter = require('./routes/transactions');
const cardRouter = require('./routes/card');
const accountRouter = require('./routes/account');
var app = express(); 

// JSON-parserit
app.use(logger('dev'));
app.use(express.json());
app.use(express.urlencoded({ extended: false }));
app.use(cookieParser());

// login ei tarvitse autentikointia
app.use('/login', loginRouter);

// transactions-reitit JWT:llä
app.use('/transactions', authenticateToken, transactionsRouter);
app.use('/card', cardRouter);

// Kaikki muut reitit suojataan tokenilla
//app.use(authenticateToken);
app.use('/', indexRouter);
app.use('/users', usersRouter);
app.use('/account', accountRouter);

app.use(express.static(path.join(__dirname, 'public')));



module.exports = app;