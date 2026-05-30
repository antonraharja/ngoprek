-- Homework 11, problem 3 -- solution module.

local M = {}

local count = 0

function M.increment()
    count = count + 1
end

function M.get()
    return count
end

function M.reset()
    count = 0
end

return M
